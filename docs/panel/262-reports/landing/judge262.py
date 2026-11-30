"""Lane land262: each cell of run262.sh's results held to what panel 262's R1 promises for its row.
python3 -I judge262.py <out dir> [<seat's ffi main dir> <seat's ffi main summary>]
Prints every cell with R1's expectation and OK or MOVED/FALSE, then the counts."""
import os
import re
import sys

O = sys.argv[1]
MAY = {"RUN", "STANDING", "SWITCHED", "REENTERED", "ONSTACK", "HELD", "UNFOLLOWED", "PARKED", "CALLED"}
# Step 199j's stop at a handler's own switch (defect 2871) is no callback's abort: R1 promises no run to such a
# program and does not state the stop, so a may row that meets it is told apart, never read as R1's words.
RUN = {"RUN"}


def cls(path, exit_code=None):
    t = open(path, encoding="utf-8", errors="replace").read()
    lines = t.rstrip("\n").split("\n")
    if exit_code is None:
        m = re.match(r"exit (\d+)$", lines[-1])
        exit_code = int(m.group(1)) if m else -1
    pairs = [
        ("ran as a signal handler: the system called it", "DELIVERED"),
        ("naming a context that the code the signal interrupted was itself switching", "SWITCH-STOP"),
        ("jumped off that stack, leaving the handler", "PARKED"),
        ("had not been seen to end: either C called it", "STANDING"),
        ("had switched to another context", "SWITCHED"),
        ("jumped into stack frames the thread had already left", "REENTERED"),
        ("onto a stack a context switch had entered", "ONSTACK"),
        ("onto a stack `makecontext` was given", "HELD"),
        ("jumped to a buffer this runtime holds no", "UNFOLLOWED"),
        ("was called from inside a signal handler: C called it while handling", "CALLED"),
        ("ran on a thread this program did not start", "THREAD"),
        ("jumped out of the code it interrupted", "JUMP258"),
        ("entered again before a call into it had finished", "GUARD-D"),
        ("used this runtime", "GUARD-D"),
        ("callbacks C called have not returned", "ROOM"),
        ("stack exhausted", "STACK"),
        ("AddressSanitizer: stack-overflow", "ASAN-STACKOVERFLOW"),
        ("ERROR: AddressSanitizer", "ASAN"),
        ("AddressSanitizer:DEADLYSIGNAL", "ASAN"),
    ]
    a = None
    for needle, name in pairs:
        if needle in t:
            a = name
            break
    if a is None:
        a = "RUN" if exit_code == 0 else f"EXIT{exit_code}"
    if exit_code == 0 and ("WARNING: ASan" in t or "AddressSanitizer" in t or "runtime error:" in t):
        a += "+SANWARN"
    return a


def expect(name, row):
    """R1's verdict for a row, as the set of classes it allows, and the table row it comes from."""
    if name in ("h1", "h3", "h7", "h9", "h10", "h13", "n1", "n2", "n3"):
        return RUN, "ended, or no handler: no abort in these words"
    if name in ("h2", "h4", "h5", "h6", "h8", "h11", "h12", "p4s", "p4x", "p4d", "uw", "same"):
        return MAY, "may"
    if name == "n4":
        return {"THREAD"}, "aborts, its thread's words"
    if name in ("escape_carved", "escape_heap", "mj_carved", "fm_top", "fm_zero", "other", "watched", "p4j"):
        return RUN, "no handler / ended: no abort in these words"
    if name == "wide":
        return RUN, "ended N times: no abort in these words"
    if name == "so":
        return {"STACK", "ASAN-STACKOVERFLOW", "ASAN"}, "R1 silent (n/a); spec section 9: aborts"
    if name == "ck":
        on, how, to = re.match(r"on(\d)how(\d)to(\d)", row).groups()
        if to == "1" and how == "0":
            return RUN, "siglongjmp back into the call the signal interrupted: ended"
        return MAY, "a setcontext, or not back into the interrupted call: may"
    return None, "?"


rows = []
for line in open(os.path.join(O, "results.txt"), encoding="utf-8"):
    p = line.split()
    if len(p) < 4:
        continue
    name, row, mode = p[0], p[1], p[2]
    if p[3] == "BUILD-FAILED":
        rows.append((name, row, mode, "BUILD-FAILED", "?", "BUILD-FAILED " + " ".join(p[4:])))
        continue
    if row.startswith("rate"):
        counts = dict(x.split(":") for x in p[3:])
        allowed = {"RUN", "JUMP258"} if name in ("wd", "wdc") else {"RUN", "GUARD-D", "JUMP258"}
        bad = {k: v for k, v in counts.items() if k not in allowed}
        rows.append((name, row, mode, " ".join(p[3:]), "/".join(sorted(allowed)), "OK" if not bad else "FALSE"))
        continue
    got = p[3:]
    allowed, why = expect(name, row)
    if allowed is None:
        verdict = "NO-EXPECTATION"
    else:
        base = [g.split("+")[0] for g in got]
        verdict = "OK" if all(b in allowed for b in base) else "FALSE"
        if verdict == "FALSE" and allowed is MAY and all(b in allowed or b == "SWITCH-STOP" for b in base):
            verdict = "OK-OUTSIDE (199j's stop at the handler's switch)"
    rows.append((name, row, mode, " ".join(got), why, verdict))

# The ffi-pragmatist's cells: the summary lines carry the exit, the files the words
FFI_EXPECT = {
    ("uvq", "work"): {"THREAD"}, ("pt", "dispatch"): {"THREAD"}, ("pt", "timer"): {"THREAD"},
    ("pt", "mq"): {"THREAD"}, ("pt", "gai"): {"THREAD"},
}


def ffi_expect(prog, tag):
    base = prog.replace("-san", "")
    for (p, t), s in FFI_EXPECT.items():
        if base == p and tag == t:
            return s, "aborts, its thread's words"
    if base == "sst":
        if tag.endswith("deep"):
            return {"STACK", "ASAN-STACKOVERFLOW", "REENTERED", "ASAN"}, "section 9 after it (deep), or RL/JR/JL held for good"
        if tag.startswith("RR") or tag.startswith("RRs"):
            return RUN, "RR ended by its return"
        return MAY, "RL started again; JR, JL left another way: may"
    if base == "gt":
        return MAY, "a swapcontext: may"
    if base == "gtc":
        return MAY, "a swapcontext: may (runs)"
    return RUN, "no abort in these words"


seat = {}
if len(sys.argv) > 3:
    sdir, ssum = sys.argv[2], sys.argv[3]
    for line in open(ssum, encoding="utf-8", errors="replace"):
        m = re.match(r"(\S+) (\S+) (\d) exit (\d+):", line)
        if m:
            b, t, r, e = m.groups()
            f = os.path.join(sdir, f"o-{b}-{t}-{r}.txt")
            if os.path.exists(f):
                seat.setdefault((b, t), []).append(cls(f, int(e)))

for sub, summ, pat in (
    ("fp", "fp-cells.txt", r"(\S+) (\S+) (\d) exit (\d+):"),
    ("fp-sst-s", "fp-sst-s.txt", r"(\S+) (\S+) (conly\d) (\d) exit (\d+):"),
    ("fp-gtc", "fp-gtc.txt", r"(\S+) (\d) exit (\d+):"),
):
    sp = os.path.join(O, summ)
    if not os.path.exists(sp):
        continue
    cells = {}
    for line in open(sp, encoding="utf-8", errors="replace"):
        m = re.match(pat, line)
        if not m:
            if "BUILD FAIL" in line or "NO BINARY" in line:
                rows.append(("ffi", sub, "-", line.strip()[:160], "?", "BUILD-FAILED"))
            continue
        g = m.groups()
        if sub == "fp":
            b, t, r, e = g
            f = os.path.join(O, sub, f"o-{b}-{t}-{r}.txt")
        elif sub == "fp-sst-s":
            b, v, c, r, e = g
            t = f"{v}-{c}"
            f = os.path.join(O, sub, f"o-{b}-{v}-{c}-{r}.txt")
        else:
            b, r, e = g
            t = "none"
            f = os.path.join(O, sub, f"o-{b}-{r}.txt")
        cells.setdefault((b, t), []).append(cls(f, int(e)) if os.path.exists(f) else f"NOFILE(exit {e})")
    for (b, t), got in cells.items():
        allowed, why = ffi_expect(b, t)
        base = [g.split("+")[0] for g in got]
        verdict = "OK" if all(x in allowed for x in base) else "FALSE"
        if verdict == "FALSE" and allowed is MAY and all(x in allowed or x == "SWITCH-STOP" for x in base):
            verdict = "OK-OUTSIDE (199j's stop at the handler's switch)"
        s = seat.get((b, t))
        if s is not None and sorted(x.split("+")[0] for x in s) != sorted(base):
            verdict += " (seat's main: " + " ".join(s) + ")"
        mode = "sanitize" if b.endswith("-san") else "plain"
        rows.append((b.replace("-san", ""), t, mode, " ".join(got), why, verdict))

bad = 0
for r in rows:
    print(" | ".join(r))
    if not r[5].startswith("OK"):
        bad += 1
print(f"cells {len(rows)}, not OK {bad}")
