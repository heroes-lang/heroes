# Before any session: whether the area is what the brief says. Panel 253's tools/check_area.py, with panel 274's
# repairs of it. It asks:
# 1. the area is the top of an empty git repository of its own (no commit, no ref, a .gitignore of `*` alone, the
#    local user `reader` <reader@invalid>), and so is each s/<label>/, with a clean status;
# 2. inputs/spec.md is the bytes make_sessions.sh pinned, and inputs/spec-Y.md is variant_y.py of it;
# 3. order.txt holds 16 labels, key.txt the same and the preflight, eight of each arm, and s/ holds their folders alone;
# 4. each folder holds EXACTLY its arm's three files at their sources' bytes, and no CLAUDE.md, AGENTS.md or memory;
# 5. the home and the temporary folder of a session that has not run stand inside the area and are empty;
# 6. no word of names.txt, of the owner's name or of the home folder stands in what a session reads;
# 7. run.sh's code, its comment lines left out, holds the redirections, the variables, the flags and the ceiling.
# usage: python3 -I tools/check_area.py
import hashlib, os, subprocess, sys, tempfile
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common
area, bad = common.area, []

def sha(p):
    return hashlib.sha256(open(p, 'rb').read()).hexdigest() if os.path.isfile(p) else 'missing'

def git(d, *a):
    r = subprocess.run(['git', '-C', d, *a], capture_output=True, text=True,
                       env={'PATH': os.environ['PATH'], 'GIT_CEILING_DIRECTORIES': os.path.dirname(d), 'HOME': os.path.join(area, 'tmps')})
    return r.returncode, r.stdout.strip()

def empty_repo(d, who):
    rc, top = git(d, 'rev-parse', '--show-toplevel')
    if rc != 0 or os.path.realpath(top) != os.path.realpath(d):
        bad.append(f'{who}: not the top of its own git repository')
    if git(d, 'for-each-ref')[1] or git(d, 'rev-parse', '--verify', '-q', 'HEAD')[0] == 0:
        bad.append(f'{who}: holds a ref or a commit')
    if git(d, 'config', '--local', 'user.name')[1] != 'reader' or git(d, 'config', '--local', 'user.email')[1] != 'reader@invalid':
        bad.append(f'{who}: its user is not reader <reader@invalid>')
    gi = os.path.join(d, '.gitignore')
    if not os.path.isfile(gi) or open(gi).read().strip() != '*':
        bad.append(f'{who}: .gitignore does not hold `*` alone')
    if git(d, 'status', '--porcelain')[1]:
        bad.append(f'{who}: git status is not clean')

if not os.path.isdir(area):
    print('check_area: no area (bash tools/make_sessions.sh makes it)')
    sys.exit(2)
empty_repo(area, 'the area')
X, Y = os.path.join(area, 'inputs', 'spec.md'), os.path.join(area, 'inputs', 'spec-Y.md')
if sha(X) != open(os.path.join(common.runner, 'spec-X.sha256')).read().split()[0]:
    bad.append('inputs/spec.md: not the bytes spec-X.sha256 names')
fd, tmp = tempfile.mkstemp(dir=os.path.join(area, 'inputs'))
os.close(fd)
made = subprocess.run([sys.executable, '-I', os.path.join(common.briefs, 'blind', 'variant_y.py'), X, tmp], capture_output=True)
if made.returncode != 0 or sha(tmp) != sha(Y):
    bad.append('inputs/spec-Y.md: not what variant_y.py makes of inputs/spec.md (bash tools/make_sessions.sh --again)')
os.remove(tmp)

arms = {w[0]: dict(p.split('=', 1) for p in w[1:]) for w in (l.split() for l in common.lines('arms.txt'))}
key = dict(l.split() for l in common.lines('key.txt', area))
order = common.lines('order.txt', area)
if len(order) != 16 or len(set(order)) != 16 or set(key) != set(order) | {'preflight'}:
    bad.append('order.txt does not hold 16 labels, or key.txt others than those and the preflight')
if sorted(key[l] for l in order if l in key) != ['X'] * 8 + ['Y'] * 8:
    bad.append('key.txt does not hold eight sessions of each arm')
if sorted(os.listdir(os.path.join(area, 's'))) != sorted(key):
    bad.append('s/ holds other folders than key.txt names')
texts = {}
for label in sorted(key):
    d = os.path.join(area, 's', label)
    if not os.path.isdir(d):
        continue
    empty_repo(d, label)
    want = {f: os.path.join(area if src.startswith('inputs/') else common.briefs, src) for f, src in arms[key[label]].items()}
    if sorted(f for f in os.listdir(d) if f not in ('.git', '.gitignore')) != sorted(want):
        bad.append(f'{label}: files other than {sorted(want)}')
    for f, src in want.items():
        texts[src] = open(src, errors='replace').read()
        if sha(os.path.join(d, f)) != sha(src):
            bad.append(f'{label}: {f} is not the bytes of its source')
    for kind in ('homes', 'tmps', 'out'):
        k = os.path.join(area, kind, label)
        if not os.path.isdir(k):
            bad.append(f'{label}: {kind}/{label} is missing')
        elif kind != 'out' and common.said(label) is None and os.listdir(k):
            bad.append(f'{label}: {kind}/{label} is not empty and the session has not run')
texts['the prompt'] = common.PROMPT
words = common.lines('names.txt') + common.owner_names() + [os.path.expanduser('~')]
for i, w in enumerate(words):
    for f, t in texts.items():
        if w in t:
            bad.append(f'word {i + 1} of the {len(words)} looked for stands in {os.path.basename(f)}: a scan would read it as a leak')
code = '\n'.join(l for l in open(os.path.join(common.runner, 'run.sh')).read().splitlines() if not l.lstrip().startswith('#'))
for need in ('< /dev/null', 'HOME="$AREA/homes/$label"', 'TMPDIR="$AREA/tmps/$label" CLAUDE_CODE_TMPDIR="$AREA/tmps/$label"',
             '--bare --restricted --safe-mode --strict-mcp-config --model "$MODEL"', '--tools "Read" --allowedTools "Read"',
             '--max-budget-usd "$CAP"', 'CEILING=20.00', 'CAP=%.2f\n' % common.CAP):
    if need not in code:
        bad.append(f'run.sh does not hold {need!r}')
for b in bad:
    print(b)
print(f'check_area: the area, {len(key)} folders, {len(texts)} texts sessions read, {len(words)} words looked for, {len(bad)} faults')
sys.exit(2 if bad else 0)
