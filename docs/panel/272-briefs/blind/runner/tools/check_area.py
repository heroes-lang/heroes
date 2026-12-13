# Before any spend: panel 270's check_area.py (itself panel 266's), changed for panel 272's two tasks of two variants
# (prepared 2026-12-11). Asked of EACH session's folder:
# 1. s/<label>/ is the top of its own git repository, with no commit and no ref, a .gitignore holding `*` alone, a
#    local user `reader` <reader@invalid>, and a clean status;
# 2. it holds exactly its task's files, each at the bytes of inputs/ its variant names, and no CLAUDE.md, AGENTS.md,
#    MEMORY.md or memory folder;
# 3. its HOME (homes/<label>/) and TMPDIR (tmps/<label>/) stand inside the area, empty where the session has not run;
# 4. run.sh starts every session with standard input from /dev/null, HOME, TMPDIR and CLAUDE_CODE_TMPDIR inside the
#    area (read in run.sh's own text).
# Added for this sitting: a file of a session, or of inputs/, holding `PENDING-FILL` is a PENDING fault (task 1 B's
# output and status, which tools/fill.sh writes from the built route), told apart from every other fault.
# Exit 0: no fault. Exit 3: PENDING faults alone, which run.sh admits for its free preflight only. Exit 2: any other.
# usage (from runner/): python3 -I tools/check_area.py
import hashlib, os, subprocess, sys
runner = os.getcwd()
area = os.path.dirname(runner)
inp = os.path.join(area, 'inputs')
bad, pending = [], []
MARK = b'PENDING-FILL'
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()
def git(d, *a):
    r = subprocess.run(['git', '-C', d, *a], capture_output=True, text=True,
                       env={'PATH': os.environ['PATH'], 'GIT_CEILING_DIRECTORIES': os.path.join(area, 's'), 'HOME': os.path.join(area, 'tmps')})
    return r.returncode, r.stdout.strip()
for f in sorted(os.listdir(inp)):
    if MARK in open(os.path.join(inp, f), 'rb').read():
        pending.append(f'PENDING inputs/{f}: holds PENDING-FILL (tools/fill.sh writes it)')
key = dict(l.split() for l in open(os.path.join(runner, 'key.txt')) if l.strip())
key['preflight'] = '2-A'
for label in sorted(os.listdir(os.path.join(area, 's'))):
    d = os.path.join(area, 's', label)
    tv = key.get(label, '?')
    if tv not in ('1-A', '1-B', '2-A', '2-B'):
        bad.append(f'{label}: in no task (key.txt)')
        continue
    task, variant = tv.split('-')
    rc, top = git(d, 'rev-parse', '--show-toplevel')
    if rc != 0 or os.path.realpath(top) != os.path.realpath(d):
        bad.append(f'{label}: not the top of its own git repository (toplevel {top!r})')
    if git(d, 'for-each-ref')[1]:
        bad.append(f'{label}: holds a ref')
    if git(d, 'rev-parse', '--verify', '-q', 'HEAD')[0] == 0:
        bad.append(f'{label}: holds a commit')
    if git(d, 'config', '--local', 'user.name')[1] != 'reader' or git(d, 'config', '--local', 'user.email')[1] != 'reader@invalid':
        bad.append(f'{label}: its user is not reader <reader@invalid>')
    gi = os.path.join(d, '.gitignore')
    if not os.path.isfile(gi) or open(gi).read().strip() != '*':
        bad.append(f'{label}: .gitignore does not hold `*` alone')
    st = git(d, 'status', '--porcelain', '--ignored=no')[1]
    if st:
        bad.append(f'{label}: git status is not clean: {st[:120]!r}')
    want = {'brief.md': os.path.join(inp, 'brief.md'), 'printers.hero': os.path.join(inp, 'printers.hero')}
    if task == '1':
        want['task.md'] = os.path.join(inp, f'task1-{variant}.md')
        want['spec.md'] = os.path.join(inp, 'spec-A.md')
        want['build-output.txt'] = os.path.join(inp, f'build-output-{variant}.txt')
    else:
        want['task.md'] = os.path.join(inp, 'task2.md')
        want['spec.md'] = os.path.join(inp, f'spec-{variant}.md')
        want['clock.hero'] = os.path.join(inp, 'clock.hero')
    have = sorted(f for f in os.listdir(d) if f not in ('.git', '.gitignore'))
    ran = os.path.isfile(os.path.join(area, 'out', label, 'run.json'))
    extra = [f for f in have if f not in want and not (ran and f == 'report.md')]
    if extra:
        bad.append(f'{label}: files beyond its task\'s: {extra}')
    for f, src in want.items():
        p = os.path.join(d, f)
        if not os.path.isfile(p) or sha(p) != sha(src):
            bad.append(f'{label}: {f} missing or not the bytes of {os.path.relpath(src, area)}')
        elif MARK in open(p, 'rb').read():
            pending.append(f'PENDING {label}: {f} holds PENDING-FILL')
    for w in ('CLAUDE.md', 'AGENTS.md', 'MEMORY.md', 'memory'):
        if os.path.exists(os.path.join(d, w)):
            bad.append(f'{label}: holds {w}')
    for kind in ('homes', 'tmps', 'out'):
        k = os.path.join(area, kind, label)
        if not os.path.isdir(k):
            bad.append(f'{label}: {kind}/{label} is missing')
        elif not ran and kind != 'out' and os.listdir(k):
            bad.append(f'{label}: {kind}/{label} is not empty and the session has not run')
run = open(os.path.join(runner, 'run.sh')).read()
for need in ('< /dev/null', 'HOME="$AREA/homes/$label"', 'TMPDIR="$AREA/tmps/$label" CLAUDE_CODE_TMPDIR="$AREA/tmps/$label"'):
    if need not in run:
        bad.append(f'run.sh does not hold {need!r}')
for b in bad + pending:
    print(b)
print(f"check_area: {len(os.listdir(os.path.join(area, 's')))} folders, {len(bad)} faults, {len(pending)} pending")
sys.exit(2 if bad else (3 if pending else 0))
