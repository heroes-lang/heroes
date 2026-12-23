# Before any spend, panel 270's blind reading (feature 3233): panel 274's tools/check_area.py. It asks:
# 1. the area (tools/area.py) is the top of an empty git repository of its own: no commit, no ref, a .gitignore
#    holding `*` alone, a local user `reader` <reader@invalid>;
# 2. inputs/spec.md and inputs/spec-C.md are the bytes runner/inputs.sha256 names;
# 3. every folder under s/ is a label of key.txt, and every label of key.txt and order.txt has its folder; each
#    s/<label>/ is the top of its own empty git repository (as 1), with a clean status, holding EXACTLY its arm's
#    files (runner/arms.txt), each at the bytes of its source under docs/panel/270-briefs/blind/ or inputs/, and no
#    CLAUDE.md, AGENTS.md, MEMORY.md or memory folder; a session that has run may also hold its report.md;
# 4. its HOME (homes/<label>/), TMPDIR (tmps/<label>/) and out/<label>/ stand inside the area, the first two
#    empty where the session has not run;
# 5. no name of tools/names.py stands in any file a session reads, nor in the prompt, and no path of this machine;
# 6. run.sh's code, its comment lines left out, starts every session with standard input from /dev/null, HOME,
#    TMPDIR and CLAUDE_CODE_TMPDIR inside the area, --bare and the model, holds the author's 20.00 USD, and asks for
#    the registered predictions.
# A fault says a label and never its arm.
# usage (from runner/): python3 -I tools/check_area.py
import hashlib, os, subprocess, sys
runner = os.getcwd()
briefs = os.path.normpath(os.path.join(runner, '..', '..'))
area = subprocess.run([sys.executable, '-I', os.path.join(runner, 'tools', 'area.py')], capture_output=True, text=True, check=True).stdout.strip()
PROMPT = "Read brief.md in this directory and follow it exactly. Your inputs are the files in this directory only. Write report.md here. Answer in English."
HEADING = '## The prediction for the blind reading, registered first'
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

# 2. the inputs
for line in open(os.path.join(runner, 'inputs.sha256')):
    want, name = line.split()
    p = os.path.join(area, 'inputs', name)
    if not os.path.isfile(p) or sha(p) != want:
        bad.append(f'inputs/{name}: missing or not {want[:16]}...')

# 3. and 4. the session folders
arms = {}
for line in open(os.path.join(runner, 'arms.txt')):
    w = line.split()
    if w:
        arms[w[0]] = {pair.split('=', 1)[0]: pair.split('=', 1)[1] for pair in w[2:]}
key = dict(l.split() for l in open(os.path.join(runner, 'key.txt')) if l.strip())
order = [l.strip() for l in open(os.path.join(runner, 'order.txt')) if l.strip()]
folders = sorted(os.listdir(os.path.join(area, 's')))
for label in sorted(set(key) | set(order)):
    if label not in folders:
        bad.append(f'{label}: in key.txt or order.txt, and no folder s/{label}')
for label in order:
    if label not in key:
        bad.append(f'{label}: in order.txt and not in key.txt')
read_by_sessions = {}
for label in folders:
    d = os.path.join(area, 's', label)
    arm = key.get(label)
    if arm not in arms:
        bad.append(f'{label}: in no arm')
        continue
    empty_repo(d, os.path.join(area, 's'), label)
    st = git(d, os.path.join(area, 's'), 'status', '--porcelain', '--ignored=no')[1]
    if st:
        bad.append(f'{label}: git status is not clean: {st[:120]!r}')
    want = {}
    for dest, src in arms[arm].items():
        want[dest] = os.path.join(area, src) if src.startswith('inputs/') else os.path.join(briefs, src)
        read_by_sessions[want[dest]] = True
    have = sorted(f for f in os.listdir(d) if f not in ('.git', '.gitignore'))
    ran = os.path.isfile(os.path.join(area, 'out', label, 'run.json'))
    extra = [f for f in have if f not in want and not (ran and f == 'report.md')]
    if extra:
        bad.append(f'{label}: files beyond its arm\'s: {extra}')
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

# 5. no project name in what a session reads
sys.path.insert(0, os.path.join(runner, 'tools'))
from names import names as names_of
names = names_of(runner) + [os.path.expanduser('~'), '/Users/', '/private/']
texts = {p: open(p, errors='replace').read() for p in read_by_sessions if os.path.isfile(p)}
texts['the prompt'] = PROMPT
for n in names:
    for f, t in texts.items():
        if n in t:
            bad.append(f'the name {n!r} stands in {f}: a scan would read it as a leak')

# 6. run.sh's own text
run = '\n'.join(l for l in open(os.path.join(runner, 'run.sh')).read().splitlines() if not l.lstrip().startswith('#'))
for need in ('< /dev/null', 'HOME="$AREA/homes/$label"', 'TMPDIR="$AREA/tmps/$label" CLAUDE_CODE_TMPDIR="$AREA/tmps/$label"',
             '--bare', '--model claude-opus-5-5', f"grep -q -x -F '{HEADING}'", "grep -q -x -F '## The predictions of this run, registered before any paid session'", 'CEILING=20.00'):
    if need not in run:
        bad.append(f'run.sh does not hold {need!r}')

for b in bad:
    print(b)
print(f"check_area: the area and {len(folders)} folders, {len(texts)} texts sessions read, {len(names)} names, {len(bad)} faults")
sys.exit(2 if bad else 0)
