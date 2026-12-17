#!/usr/bin/env python3
"""Check lines-of-code.html against data.json, recomputing every number on its
own rather than calling build_report.py. Run from anywhere in the repository:

    python3 -I docs/measurements/065-*/verify.py [--data <file>]

It reads the page build_report.py wrote, build/loc-report/lines-of-code.html
at the repository's root, and the data.json beside this file unless --data
names another, the same file build_report.py was given.

Checks: every table cell, every tagged number in the prose, every number a
chart prints appears in the table beside it (CL-035), no dash U+2014/U+2013,
no Italian word left. Exit 1 on the first class of failure, listing each.
"""
import ast
import json
import os
import re
import subprocess
import sys
from html.parser import HTMLParser

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = subprocess.run(["git", "rev-parse", "--show-toplevel"], cwd=HERE, capture_output=True, check=True,
                      text=True).stdout.strip()
OUT = os.path.join(ROOT, "build", "loc-report")
DATA = (os.path.abspath(sys.argv[sys.argv.index("--data") + 1]) if "--data" in sys.argv
        else os.path.join(HERE, "data.json"))
d = json.load(open(DATA, encoding="utf-8"))
page = open(os.path.join(OUT, "lines-of-code.html"), encoding="utf-8").read()
A, P = d["areas"], d["compiler_parts"]
B = ("program", "test", "generated")


def n(v):
    return f"{v:,}"


def s(part, whole):
    return f"{100 * part / whole:.1f}%"


def ln(b):
    return b["code"] + b["comment"]


class Grab(HTMLParser):
    """Collects table cells by (table id, row key, column), tagged prose
    numbers by key, and chart tip values by figure."""

    def __init__(self):
        super().__init__()
        self.cells, self.q, self.vals, self.rows = {}, [], [], {}
        self.table = self.key = self.col = self.qk = self.fig = None
        self.cls, self.buf = None, ""

    def handle_starttag(self, tag, attrs):
        a = dict(attrs)
        if tag == "table":
            self.table = a.get("id")
            self.rows[self.table] = []
        elif tag == "tr" and "data-key" in a:
            self.key = a["data-key"]
            self.rows[self.table].append((self.key, a.get("class", "")))
        elif tag == "td" and "data-col" in a:
            self.col, self.buf = a["data-col"], ""
        elif tag == "span" and "data-q" in a:
            self.qk, self.buf = a["data-q"], ""
        elif tag == "text" and a.get("class") == "val":
            self.fig, self.buf = a["data-fig"], ""

    def handle_endtag(self, tag):
        if tag == "td" and self.col:
            self.cells[(self.table, self.key, self.col)] = self.buf.strip()
            self.col = None
        elif tag == "span" and self.qk:
            self.q.append((self.qk, self.buf.strip()))
            self.qk = None
        elif tag == "text" and self.fig:
            self.vals.append((self.fig, self.buf.strip()))
            self.fig = None
        elif tag == "table":
            self.table = None

    def handle_data(self, data):
        if self.col or self.qk or self.fig:
            self.buf += data


g = Grab()
g.feed(page)
fails, checked = [], 0


def expect(where, got, want):
    global checked
    checked += 1
    if got != want:
        fails.append(f"{where}: page {got!r}, data.json {want!r}")


# ---- expected values, recomputed
W = {a: {b: ln(A[a][b]) for b in B} for a in A}
T = {b: sum(W[a][b] for a in A) for b in B}
hand = T["program"] + T["test"]
every = hand + T["generated"]


def check_table(tid, want_rows):
    """want_rows: key -> {col: str}. Every expected cell must be on the page,
    and every cell on the page must be expected."""
    seen = {(k, c) for (t, k, c) in g.cells if t == tid}
    for key, cols in want_rows.items():
        for col, v in cols.items():
            expect(f"{tid}[{key}].{col}", g.cells.get((tid, key, col)), v)
            seen.discard((key, col))
    for key, col in sorted(seen):
        fails.append(f"{tid}[{key}].{col}: on the page, not expected")


def grouped(tid, value_of, cols_of, whole):
    """A table whose areas under 1% of whole sit as 'sub' rows under an
    'other-group' row: recompute membership, the group's sums and each row."""
    rows = dict(g.rows[tid])
    want = {}
    nonzero = [a for a in A if value_of(a) > 0]
    for a in nonzero:
        small = value_of(a) < whole / 100
        cls = rows.get(a)
        expect(f"{tid}[{a}] row class", cls, "sub" if small else "")
        want[a] = cols_of([a])
    subs = [a for a in nonzero if value_of(a) < whole / 100]
    if subs:
        want["other-group"] = cols_of(subs)
    want["total"] = cols_of(list(A))
    check_table(tid, want)


# 2. hand-or-generated
check_table("t-hand-or-generated", {
    **{b: {"lines": n(T[b]), "share": s(T[b], every)} for b in B},
    "total": {"lines": n(every), "share": s(every, every)}})

# 3. by-area
grouped("t-by-area", lambda a: W[a]["program"] + W[a]["test"],
        lambda xs: {"program": n(sum(W[a]["program"] for a in xs)), "test": n(sum(W[a]["test"] for a in xs)),
                    "total": n(sum(W[a]["program"] + W[a]["test"] for a in xs)),
                    "share": s(sum(W[a]["program"] + W[a]["test"] for a in xs), hand)}, hand)

# 4. generated-origin
grouped("t-generated-origin", lambda a: W[a]["generated"],
        lambda xs: {"lines": n(sum(W[a]["generated"] for a in xs)),
                    "files": n(sum(A[a]["generated"]["files"] for a in xs)),
                    "share": s(sum(W[a]["generated"] for a in xs), T["generated"])}, T["generated"])


# 5. language
def lang(c):
    return {"code": n(c["code"]), "comment": n(c["comment"]), "blank": n(c["blank"]),
            "total": n(c["code"] + c["comment"] + c["blank"]), "cshare": s(c["comment"], c["code"] + c["comment"])}


both = {k: A["compiler"]["program"][k] + A["runtime"]["program"][k] for k in ("code", "comment", "blank")}
check_table("t-language", {"compiler": lang(A["compiler"]["program"]), "runtime": lang(A["runtime"]["program"]),
                           "total": lang(both)})


# 6. compiler parts, the total recomputed from the parts, not the area
def part(w):
    t = w["program"] + w["test"]
    return {"program": n(w["program"]), "test": n(w["test"]), "total": n(t), "tshare": s(w["test"], t),
            "generated": n(w["generated"])}


WP = {p: {b: ln(P[p][b]) for b in B} for p in P}
check_table("t-compiler", {**{p: part(WP[p]) for p in P},
                           "total": part({b: sum(WP[p][b] for p in P) for b in B})})


# 7. rebel
def reb(w):
    return {"program": n(w["program"]), "test": n(w["test"]), "generated": n(w["generated"]),
            "total": n(w["program"] + w["test"] + w["generated"])}


R = [a for a in A if a.startswith("rebel/")]
check_table("t-rebel", {**{a: reb(W[a]) for a in R}, "total": reb({b: sum(W[a][b] for a in R) for b in B})})

# ---- the prose
src = open(os.path.join(HERE, "loc.py"), encoding="utf-8").read()
keep = [x for x in ast.parse(src).body if isinstance(x, ast.FunctionDef)
        or (isinstance(x, ast.Assign) and any(getattr(t, "id", "") in ("EXTS", "GENERATED") for t in x.targets))]
ns = {"re": re, "os": os}
exec(compile(ast.Module(body=keep, type_ignores=[]), "loc.py", "exec"), ns)
gh = {"files": 0, "code": 0, "comment": 0}
for raw in subprocess.run(["git", "ls-files", "-z", "tests/golden"], cwd=ROOT, capture_output=True,
                          check=True).stdout.split(b"\0"):
    path = raw.decode()
    if not path.endswith(".h"):
        continue
    try:
        text = open(os.path.join(ROOT, path), "rb").read().decode("utf-8").splitlines()
    except (OSError, UnicodeDecodeError):
        continue
    if ns["is_generated"](text):
        continue
    gh["files"] += 1
    for kind, _ in ns["classify"](path, text):
        if kind != "blank":
            gh[kind] += 1

cp, cw, lib = A["compiler"]["program"], W["compiler"], W["rebel/library"]
lead = max((a for a in A), key=lambda a: W[a]["program"] + W[a]["test"])
top3 = sorted(A, key=lambda a: -W[a]["generated"])[:3]
Q = {
    "program": n(T["program"]), "test": n(T["test"]), "written": n(hand), "generated": n(T["generated"]),
    "all": n(every), "lang": n(W["compiler"]["program"] + W["runtime"]["program"]),
    "share_written": s(hand, every), "share_generated": s(T["generated"], every),
    "gen_top3_share": s(sum(W[a]["generated"] for a in top3), T["generated"]),
    "area_" + lead: n(W[lead]["program"] + W[lead]["test"]),
    "compiler_comment_per100": str(round(100 * cp["comment"] / (cp["code"] + cp["comment"]))),
    "compiler_test_share": s(cw["test"], cw["program"] + cw["test"]),
    "compiler_generated": n(cw["generated"]), "compiler_generated_files": n(A["compiler"]["generated"]["files"]),
    "runtime_generated": n(W["runtime"]["generated"]), "runtime_generated_files": n(A["runtime"]["generated"]["files"]),
    "rebel_lib_all": n(sum(lib.values())), "rebel_lib_gen_share": s(lib["generated"], sum(lib.values())),
    "skipped": str(len(d["skipped"])),
    "golden_h_files": n(gh["files"]), "golden_h_code": n(gh["code"]), "golden_h_lines": n(gh["code"] + gh["comment"]),
}
for key, got in g.q:
    if key not in Q:
        fails.append(f"prose number {key!r} ({got}) has no recomputation")
    else:
        expect(f"prose {key}", got, Q[key])
for key in set(Q) - {k for k, _ in g.q}:
    fails.append(f"prose number {key!r} expected, not on the page")

# ---- each chart's printed numbers stand in its table
for fig, v in g.vals:
    checked += 1
    in_table = {val for (t, _, _), val in g.cells.items() if t == "t-" + fig}
    if v not in in_table:
        fails.append(f"chart {fig}: {v} is not in table t-{fig}")

# ---- dashes and Italian
for bad in ("\u2014", "\u2013"):
    if bad in page:
        fails.append(f"dash U+{ord(bad):04X} on the page")
ITALIAN = r"\b(righe|riga|codice|commenti|commento|scritte|scritto|generate|generati|programma|cartella|cartelle|" \
          r"totale|quota|altro|altri|aree|area di|sotto|della|delle|degli|sono|linguaggio|compilatore|libreria|" \
          r"esempi|vuote|insieme|tutto|tutte|il|gli|che|non|per|con|una|uno|misurato|limiti)\b"
text_only = re.sub(r"<style.*?</style>|<[^>]+>", " ", page, flags=re.S)
for w in sorted(set(m.group(0) for m in re.finditer(ITALIAN, text_only, flags=re.I))):
    fails.append(f"Italian word on the page: {w!r}")

print(f"{checked} values checked, {len(g.cells)} table cells, {len(g.q)} prose numbers, {len(g.vals)} chart numbers")
if fails:
    print("\n".join(fails))
    sys.exit(1)
print("all equal to data.json; no dash; no Italian word")
