# Before any spend: panel 270's check_area.py (itself panel 266's), changed for panel 271's three tasks and seven arms
# and for the package folder of task 1 (M-homed-issues, 2026-12-11). Asked of EACH session's folder:
# 1. s/<label>/ is the top of its own git repository, with no commit and no ref, a .gitignore holding `*` alone, a
#    local user `reader` <reader@invalid>, and a clean status;
# 2. it holds exactly its task's files, every file at any depth, each at the bytes of the inputs/ file its arm names,
#    and no CLAUDE.md, AGENTS.md, MEMORY.md or memory folder at any depth;
# 3. its HOME (homes/<label>/) and TMPDIR (tmps/<label>/) stand inside the area, empty where the session has not run;
# 4. run.sh starts every session with standard input from /dev/null, HOME, TMPDIR and CLAUDE_CODE_TMPDIR inside the
#    area, and reads order.txt on its own descriptor, never on a session's standard input (read in run.sh's text).
# usage (from runner/): python3 -I tools/check_area.py
import hashlib, os, subprocess, sys
runner = os.getcwd()
area = os.path.dirname(runner)
inp = os.path.join(area, 'inputs')
bad = []
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()
def git(d, *a):
    r = subprocess.run(['git', '-C', d, *a], capture_output=True, text=True,
                       env={'PATH': os.environ['PATH'], 'GIT_CEILING_DIRECTORIES': os.path.join(area, 's'), 'HOME': os.path.join(area, 'tmps')})
    return r.returncode, r.stdout.strip()
def spec_of(task, arm):
    return os.path.join(inp, f'spec-{task}{arm}.md' if f'{task}{arm}' in ('1B', '1C', '2B', '3B') else 'spec-now.md')
def wanted(task, arm):
    w = {'brief.md': os.path.join(inp, 'brief.md'), 'task.md': os.path.join(inp, f'task{task}.md'),
         'spec.md': spec_of(task, arm)}
    if task == '1':
        for f in ('u1.hero', 'u2.hero', 'u3.hero', 'heroes.toml'):
            w[f] = os.path.join(inp, 't1', f)
        w['slots/slot.h'] = os.path.join(inp, 't1', 'slot.h')
        w['slots/slot.hero'] = os.path.join(inp, 't1', 'slot-C.hero.txt' if arm == 'C' else 'slot-A.hero')
    elif task == '2':
        for f in ('c1.hero', 'c2.hero', 'c3.hero', 'park.h', 'park64.h'):
            w[f] = os.path.join(inp, 't2', f)
    else:
        for f in ('main.hero', 'heroes.toml', 'kbd.hero', 'keys.h'):
            w[f] = os.path.join(inp, 't3', f)
    return w
key = dict(l.split() for l in open(os.path.join(runner, 'key.txt')) if l.strip())
key['preflight'] = '3-A'
for label in sorted(os.listdir(os.path.join(area, 's'))):
    d = os.path.join(area, 's', label)
    tv = key.get(label, '?')
    if tv not in ('1-A', '1-B', '1-C', '2-A', '2-B', '3-A', '3-B'):
        bad.append(f'{label}: in no task (key.txt)')
        continue
    task, arm = tv.split('-')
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
    want = wanted(task, arm)
    have = []
    for root, dirs, files in os.walk(d):
        dirs[:] = [x for x in dirs if not (root == d and x == '.git')]
        for f in files:
            rel = os.path.relpath(os.path.join(root, f), d)
            if rel != '.gitignore':
                have.append(rel)
        for x in dirs + files:
            if x in ('CLAUDE.md', 'AGENTS.md', 'MEMORY.md', 'memory'):
                bad.append(f'{label}: holds {os.path.relpath(os.path.join(root, x), d)}')
    ran = os.path.isfile(os.path.join(area, 'out', label, 'run.json'))
    extra = sorted(f for f in have if f not in want and not (ran and f == 'report.md'))
    if extra:
        bad.append(f'{label}: files beyond its task\'s: {extra}')
    for f, src in want.items():
        p = os.path.join(d, f)
        if not os.path.isfile(p) or sha(p) != sha(src):
            bad.append(f'{label}: {f} missing or not the bytes of {os.path.relpath(src, area)}')
    for kind in ('homes', 'tmps', 'out'):
        k = os.path.join(area, kind, label)
        if not os.path.isdir(k):
            bad.append(f'{label}: {kind}/{label} is missing')
        elif not ran and kind != 'out' and os.listdir(k):
            bad.append(f'{label}: {kind}/{label} is not empty and the session has not run')
run = open(os.path.join(runner, 'run.sh')).read()
for need in ('< /dev/null', 'HOME="$AREA/homes/$label"', 'TMPDIR="$AREA/tmps/$label" CLAUDE_CODE_TMPDIR="$AREA/tmps/$label"',
             'done 3< order.txt', 'read -r label <&3'):
    if need not in run:
        bad.append(f'run.sh does not hold {need!r}')
for b in bad:
    print(b)
print(f"check_area: {len(os.listdir(os.path.join(area, 's')))} folders, {len(bad)} faults")
sys.exit(2 if bad else 0)
