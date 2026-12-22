# Before any spend, panel 275's blind seat (2026-12-21): panel 274's tools/check_area.py, adapted to this sitting's
# arms as files (runner/arms/<arm>.spec.md, each with its <arm>.source), its two tasks (runner/tasks.txt), its
# opaque folder names and a preflight that runs before the paid folders exist. It asks:
# 1. the area (runner/area.txt) is the top of an empty git repository of its own: no commit, no ref, a .gitignore
#    holding `*` alone, a local user `reader` <reader@invalid>;
# 2. every arm's spec is the bytes its .source names, no two arms hold the same bytes, and arm S is
#    spec/heroes-spec.md at be08d4de6 as `git show` prints it; every task file of tasks.txt under
#    docs/panel/275-briefs/ is the bytes runner/inputs.sha256 names, and no task gives a spec.md of its own;
# 3. key.txt's lines are `<folder> <arm> <task> <replicate>`, the first `preflight S task1 0` and every other folder
#    eight hex digits; once paid folders exist, order.txt names each of them once and never the preflight, every arm
#    of arms/ and every task has the same number of sessions with replicates 1..R, and no arm of key.txt is missing
#    from arms/ or the other way round; every folder under s/ is a folder of key.txt and every folder of key.txt has
#    one; each s/<folder>/ is the top of its own empty git repository, with a clean status, holding EXACTLY its
#    task's files and its arm's spec as spec.md, each at the bytes of its source, and no CLAUDE.md, AGENTS.md,
#    MEMORY.md or memory folder; a session that has run may also hold its report.md;
# 4. its HOME (homes/<folder>/), TMPDIR (tmps/<folder>/) and out/<folder>/ stand inside the area, the first two
#    empty where the session has not run;
# 5. no name of runner/names.txt stands in any file a session reads, every arm of arms/ included (a name the inputs
#    held would read as a leak in every session's scan), nor in the prompt;
# 6. run.sh's code, its comment lines left out, starts every session with standard input from /dev/null, HOME,
#    TMPDIR and CLAUDE_CODE_TMPDIR inside the area, --bare, the model and the cap, stops past 45 USD, and looks for
#    the spec-warden's heading as spec-warden.md writes it.
# usage (from runner/): python3 -I tools/check_area.py
import hashlib, os, re, subprocess, sys
runner = os.getcwd()
briefs = os.path.normpath(os.path.join(runner, '..', '..'))
area = open(os.path.join(runner, 'area.txt')).read().strip()
REPO = '/Users/joseph/Temp/heroes/heroes-lang'
S_AT = 'be08d4de6:spec/heroes-spec.md'
PROMPT = "Read brief.md in this directory and follow it exactly. Your inputs are the files in this directory only. Write report.md here. Answer in English."
HEADING = '## Predictions registered before the blind reading'
FOLDER = re.compile(r'[0-9a-f]{8}')
bad = []

def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()

def git(d, ceiling, *a):
    r = subprocess.run(['git', '-C', d, *a], capture_output=True, text=True,
                       env={'PATH': os.environ['PATH'], 'GIT_CEILING_DIRECTORIES': ceiling, 'HOME': os.path.join(area, 'tmps')})
    return r.returncode, r.stdout.strip()

def empty_repo(d, ceiling, who):
    rc, top = git(d, ceiling, 'rev-parse', '--show-toplevel')
    if rc != 0 or os.path.realpath(top) != os.path.realpath(d):
        bad.append(f'{who}: not the top of its own git repository (toplevel {top!r})')
    if git(d, ceiling, 'for-each-ref')[1]:
        bad.append(f'{who}: holds a ref')
    if git(d, ceiling, 'rev-parse', '--verify', '-q', 'HEAD')[0] == 0:
        bad.append(f'{who}: holds a commit')
    if git(d, ceiling, 'config', '--local', 'user.name')[1] != 'reader' or git(d, ceiling, 'config', '--local', 'user.email')[1] != 'reader@invalid':
        bad.append(f'{who}: its user is not reader <reader@invalid>')
    gi = os.path.join(d, '.gitignore')
    if not os.path.isfile(gi) or open(gi).read().strip() != '*':
        bad.append(f'{who}: .gitignore does not hold `*` alone')

# 1. the area
if not os.path.isdir(area):
    print(f'check_area: no area at {area}')
    sys.exit(2)
empty_repo(area, os.path.dirname(area), 'the area')

# 2. the arms and the task files
adir = os.path.join(runner, 'arms')
arms = {}
by_digest = {}
for f in sorted(os.listdir(adir)):
    if not f.endswith('.spec.md') or f.startswith('.'):
        continue
    arm = f[:-len('.spec.md')]
    p = os.path.join(adir, f)
    src = os.path.join(adir, arm + '.source')
    named = [l.split()[1] for l in open(src) if l.startswith('sha256 ')] if os.path.isfile(src) else []
    if named != [sha(p)]:
        bad.append(f'arms/{f}: not the one sha256 arms/{arm}.source names')
    by_digest.setdefault(sha(p), []).append(arm)
    arms[arm] = p
for d, same in by_digest.items():
    if len(same) > 1:
        bad.append(f'arms {same} hold the same bytes')
if 'S' not in arms:
    bad.append('arms/S.spec.md is missing')
else:
    r = subprocess.run(['git', '-C', REPO, 'show', S_AT], capture_output=True)
    if r.returncode != 0 or hashlib.sha256(r.stdout).hexdigest() != sha(arms['S']):
        bad.append(f'arms/S.spec.md is not {S_AT} as git show prints it')
tasks = {}
for line in open(os.path.join(runner, 'tasks.txt')):
    w = line.split()
    if w:
        tasks[w[0]] = {pair.split('=', 1)[0]: pair.split('=', 1)[1] for pair in w[1:]}
frozen = {}
for line in open(os.path.join(runner, 'inputs.sha256')):
    w = line.split()
    if w:
        frozen[w[1]] = w[0]
for t, files in tasks.items():
    if 'spec.md' in files:
        bad.append(f'tasks.txt: {t} gives a spec.md of its own; the arm gives it')
    for dest, src in files.items():
        p = os.path.join(briefs, src)
        if src not in frozen:
            bad.append(f'tasks.txt: {src} is not in inputs.sha256')
        elif not os.path.isfile(p) or sha(p) != frozen[src]:
            bad.append(f'{src}: missing or not the bytes inputs.sha256 names')

# 3. and 4. key.txt, order.txt and the session folders
key = {}
for n, line in enumerate(open(os.path.join(runner, 'key.txt')), 1):
    w = line.split()
    if not w:
        continue
    if len(w) != 4:
        bad.append(f'key.txt line {n}: not `<folder> <arm> <task> <replicate>`')
        continue
    if w[0] in key:
        bad.append(f'key.txt: {w[0]} twice')
    key[w[0]] = tuple(w[1:])
if key.get('preflight') != ('S', 'task1', '0'):
    bad.append('key.txt: no line `preflight S task1 0`')
paid = [l for l in key if l != 'preflight']
for label in paid:
    arm, task, rep = key[label]
    if not FOLDER.fullmatch(label):
        bad.append(f'key.txt: the folder {label!r} is not eight hex digits')
    if arm not in arms:
        bad.append(f'key.txt: {label} names the arm {arm}, which arms/ does not hold')
    if task not in tasks:
        bad.append(f'key.txt: {label} names the task {task}, which tasks.txt does not hold')
    if not rep.isdigit() or int(rep) < 1:
        bad.append(f'key.txt: {label} names the replicate {rep!r}')
order_path = os.path.join(runner, 'order.txt')
order = [l.strip() for l in open(order_path) if l.strip()] if os.path.isfile(order_path) else []
if paid:
    if not os.path.isfile(order_path):
        bad.append('key.txt names paid folders and there is no order.txt')
    if len(set(order)) != len(order):
        bad.append('order.txt names a folder twice')
    if sorted(order) != sorted(paid):
        bad.append('order.txt and key.txt do not name the same paid folders')
    cells = {}
    for label in paid:
        arm, task, rep = key[label]
        cells.setdefault((arm, task), []).append(rep)
    want_cells = {(a, t) for a in arms for t in tasks}
    if set(cells) != want_cells:
        bad.append(f'the arms and tasks of key.txt are not every arm of arms/ times every task: missing {sorted(want_cells - set(cells))}, extra {sorted(set(cells) - want_cells)}')
    sizes = {len(v) for v in cells.values()}
    if len(sizes) > 1:
        bad.append(f'the arms and tasks hold different numbers of sessions: {sorted(sizes)}')
    for c, reps in cells.items():
        if sorted(int(r) for r in reps if r.isdigit()) != list(range(1, len(reps) + 1)):
            bad.append(f'{c}: its replicates are not 1..{len(reps)}')
elif order:
    bad.append('order.txt names folders and key.txt holds only the preflight')
folders = sorted(os.listdir(os.path.join(area, 's')))
for label in sorted(set(key) | set(order)):
    if label not in folders:
        bad.append(f'{label}: in key.txt or order.txt, and no folder s/{label}')
read_by_sessions = {}
for label in folders:
    d = os.path.join(area, 's', label)
    if label not in key:
        bad.append(f'{label}: a folder under s/ that key.txt does not name')
        continue
    arm, task, _ = key[label]
    if arm not in arms or task not in tasks:
        continue
    empty_repo(d, os.path.join(area, 's'), label)
    st = git(d, os.path.join(area, 's'), 'status', '--porcelain', '--ignored=no')[1]
    if st:
        bad.append(f'{label}: git status is not clean: {st[:120]!r}')
    want = {dest: os.path.join(briefs, src) for dest, src in tasks[task].items()}
    want['spec.md'] = arms[arm]
    for src in want.values():
        read_by_sessions[src] = True
    have = sorted(f for f in os.listdir(d) if f not in ('.git', '.gitignore'))
    ran = os.path.isfile(os.path.join(area, 'out', label, 'run.json'))
    extra = [f for f in have if f not in want and not (ran and f == 'report.md')]
    if extra:
        bad.append(f'{label}: files beyond its arm\'s and its task\'s: {extra}')
    for f, src in want.items():
        p = os.path.join(d, f)
        if not os.path.isfile(src):
            bad.append(f'{label}: the source {src} is missing')
        elif not os.path.isfile(p) or sha(p) != sha(src):
            bad.append(f'{label}: {f} missing or not the bytes of {os.path.relpath(src, os.path.dirname(briefs))}')
    for w in ('CLAUDE.md', 'AGENTS.md', 'MEMORY.md', 'memory'):
        if os.path.exists(os.path.join(d, w)):
            bad.append(f'{label}: holds {w}')
    for kind in ('homes', 'tmps', 'out'):
        k = os.path.join(area, kind, label)
        if not os.path.isdir(k):
            bad.append(f'{label}: {kind}/{label} is missing')
        elif not ran and kind != 'out' and os.listdir(k):
            bad.append(f'{label}: {kind}/{label} is not empty and the session has not run')

# 5. no project name in what a session reads, every arm of arms/ asked even before it has a folder
for p in arms.values():
    read_by_sessions[p] = True
for files in tasks.values():
    for src in files.values():
        read_by_sessions[os.path.join(briefs, src)] = True
names = [l.rstrip('\n') for l in open(os.path.join(runner, 'names.txt')) if l.strip()]
texts = {p: open(p, errors='replace').read() for p in read_by_sessions if os.path.isfile(p)}
texts['the prompt'] = PROMPT
for n in names:
    for f, t in texts.items():
        if n in t:
            bad.append(f'the name {n!r} stands in {f}: a scan would read it as a leak')

# 6. run.sh's own text
run = '\n'.join(l for l in open(os.path.join(runner, 'run.sh')).read().splitlines() if not l.lstrip().startswith('#'))
for need in ('< /dev/null', 'HOME="$AREA/homes/$label"', 'TMPDIR="$AREA/tmps/$label" CLAUDE_CODE_TMPDIR="$AREA/tmps/$label"',
             '--bare', '--model claude-opus-5-5', '--max-budget-usd "$cap"', 'CAP=1.00', 'STOP_AT=45.00', 'AUTHORISED=50.00',
             f"HEADING='{HEADING}'"):
    if need not in run:
        bad.append(f'run.sh does not hold {need!r}')

for b in bad:
    print(b)
print(f"check_area: the area and {len(folders)} folders ({len(paid)} paid), {len(arms)} arms, {len(texts)} texts sessions read, {len(names)} names, {len(bad)} faults")
sys.exit(2 if bad else 0)
