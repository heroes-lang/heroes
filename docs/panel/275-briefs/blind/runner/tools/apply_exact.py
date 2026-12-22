# Panel 275's blind seat (2026-12-21): the second, independent applier tools/make_arm.sh holds `git apply` to.
# Applies a unified diff of ONE file to a copy of that file with no fuzz and no offset: every hunk's old lines
# (context and `-`) must stand at exactly the line its header names, and every hunk's line counts must be the
# header's. Writes the result to <out> and prints one line per hunk and a summary; exits 1, writing nothing, on the
# first thing that does not hold.
# usage: python3 -I tools/apply_exact.py <original> <diff> <out>
import re, sys

orig_path, diff_path, out_path = sys.argv[1], sys.argv[2], sys.argv[3]
orig = open(orig_path, 'rb').read().decode('utf-8').splitlines(keepends=True)
diff = open(diff_path, 'rb').read().decode('utf-8').splitlines(keepends=True)
HUNK = re.compile(r'^@@ -(\d+)(?:,(\d+))? \+(\d+)(?:,(\d+))? @@')


def fail(why):
    print(f'apply_exact: {why}')
    sys.exit(1)


# The hunks, each (old_start, old_count, new_start, new_count, [(mark, text)]).
hunks = []
headers = 0
i = 0
while i < len(diff):
    line = diff[i]
    if line.startswith('--- ') or line.startswith('+++ '):
        headers += 1
        i += 1
        continue
    m = HUNK.match(line)
    if not m:
        if hunks and line.strip():
            fail(f'diff line {i + 1} is neither a hunk line nor a header: {line.rstrip()[:80]!r}')
        i += 1  # `diff --git` and `index` lines before the first hunk, blank lines after the last
        continue
    a, b = int(m.group(1)), int(m.group(2) if m.group(2) is not None else 1)
    c, d = int(m.group(3)), int(m.group(4) if m.group(4) is not None else 1)
    body = []
    old = new = 0
    i += 1
    # A hunk's body is exactly as many lines as its header counts, and a no-newline marker after the last.
    while i < len(diff) and (old < b or new < d or diff[i].startswith('\\')):
        l = diff[i]
        if l.startswith('\\'):  # `\ No newline at end of file`: the line before it has no newline
            if not body:
                fail(f'diff line {i + 1}: a no-newline marker with no line before it')
            mark, text = body[-1]
            body[-1] = (mark, text[:-1] if text.endswith('\n') else text)
        elif l[:1] in (' ', '-', '+'):
            body.append((l[0], l[1:]))
        elif l in ('\n', '\r\n'):
            body.append((' ', l))  # an empty context line some tools write without its space
        else:
            fail(f'diff line {i + 1}, inside hunk {len(hunks) + 1}, is no hunk line: {l.rstrip()[:80]!r}')
        if body[-1][0] in ' -' and not l.startswith('\\'):
            old += 1
        if body[-1][0] in ' +' and not l.startswith('\\'):
            new += 1
        i += 1
    if (old, new) != (b, d):
        fail(f'hunk {len(hunks) + 1} (@@ -{a},{b} +{c},{d} @@) holds {old} old and {new} new lines before the diff ends')
    hunks.append((a, b, c, d, body))
if headers != 2:
    fail(f'the diff holds {headers} file header lines, not the two of one file')
if not hunks:
    fail('the diff holds no hunk')

out = []
at = 0  # the next line of the original not yet copied, 0-based
shift = 0
added = removed = 0
for n, (a, b, c, d, body) in enumerate(hunks, 1):
    start = a if b == 0 else a - 1
    if start < at:
        fail(f'hunk {n} starts at line {a}, before the end of the hunk before it')
    # A count of 0 names the line BEFORE the hunk, so the first line it touches is one further.
    old_pos, new_pos = (a if b else a + 1), (c if d else c + 1)
    if new_pos != old_pos + shift:
        fail(f'hunk {n}: its new start {c} is not its old start {a} moved by the {shift} lines the hunks before it added')
    want = [t for k, t in body if k in ' -']
    have = orig[start:start + b]
    if have != want:
        for j, (x, y) in enumerate(zip(want, have + [''] * len(want))):
            if x != y:
                fail(f'hunk {n}: line {start + j + 1} of the original is {y.rstrip()[:80]!r}, the diff expects {x.rstrip()[:80]!r}')
        fail(f'hunk {n}: the original ends before line {start + b}')
    out.extend(orig[at:start])
    out.extend(t for k, t in body if k in ' +')
    at = start + b
    plus = sum(1 for k, _ in body if k == '+')
    minus = sum(1 for k, _ in body if k == '-')
    added += plus
    removed += minus
    shift += plus - minus
    print(f'hunk {n}: @@ -{a},{b} +{c},{d} @@ at line {start + 1} exactly, +{plus} -{minus}')
out.extend(orig[at:])
open(out_path, 'wb').write(''.join(out).encode('utf-8'))
print(f'apply_exact: {len(hunks)} hunks applied at their stated lines, +{added} -{removed}')
