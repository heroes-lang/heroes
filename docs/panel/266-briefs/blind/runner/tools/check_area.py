# Before any spend: panel 253's check_area.py, asked of EACH session's folder rather than of one area, since each
# session's folder here is the top of an empty git repository of its own (the brief of 2026-12-04):
# 1. s/<label>/ is the top of its own git repository, with no commit and no ref, a .gitignore holding `*` alone, a
#    local user `reader` <reader@invalid>, and a clean status;
# 2. it holds exactly its sitting's files (brief.md, task.md, spec.md and the task's inputs), each at the bytes of
#    runner/briefs/ and inputs/, and no CLAUDE.md, AGENTS.md, MEMORY.md or memory folder;
# 3. its HOME (homes/<label>/) and TMPDIR (tmps/<label>/) stand inside the area, empty where the session has not run;
# 4. run.sh starts every session with standard input from /dev/null, HOME, TMPDIR and CLAUDE_CODE_TMPDIR inside the
#    area (read in run.sh's own text).
# usage (from runner/): python3 -I tools/check_area.py
import hashlib, os, subprocess, sys
runner = os.getcwd()
area = os.path.dirname(runner)
bad = []
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()
def git(d, *a):
    r = subprocess.run(['git', '-C', d, *a], capture_output=True, text=True,
                       env={'PATH': os.environ['PATH'], 'GIT_CEILING_DIRECTORIES': os.path.join(area, 's'), 'HOME': os.path.join(area, 'tmps')})
    return r.returncode, r.stdout.strip()
key = dict(l.split() for l in open(os.path.join(runner, 'key.txt')) if l.strip())
key['preflight'] = '266-0'
for label in sorted(os.listdir(os.path.join(area, 's'))):
    d = os.path.join(area, 's', label)
    sitting = key.get(label, '?-?').split('-')[0]
    if sitting not in ('266', '267'):
        bad.append(f'{label}: in no sitting (key.txt)')
        continue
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
    want = {'brief.md': os.path.join(runner, 'briefs', f'brief-{sitting}.md'),
            'task.md': os.path.join(runner, 'briefs', f'task-{sitting}.md'),
            'spec.md': os.path.join(area, 'inputs', 'spec.md')}
    for f in (('clock.hero', 'build-output.txt') if sitting == '266' else ('args.hero', 'help.txt')):
        want[f] = os.path.join(area, 'inputs', f)
    have = sorted(f for f in os.listdir(d) if f not in ('.git', '.gitignore'))
    ran = os.path.isfile(os.path.join(area, 'out', label, 'run.json'))
    extra = [f for f in have if f not in want and not (ran and f == 'report.md')]
    if extra:
        bad.append(f'{label}: files beyond its sitting\'s: {extra}')
    for f, src in want.items():
        p = os.path.join(d, f)
        if not os.path.isfile(p) or sha(p) != sha(src):
            bad.append(f'{label}: {f} missing or not the bytes of {os.path.relpath(src, area)}')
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
for b in bad:
    print(b)
print(f"check_area: {len(os.listdir(os.path.join(area, 's')))} folders, {len(bad)} faults")
sys.exit(2 if bad else 0)
