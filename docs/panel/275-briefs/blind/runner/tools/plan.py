# Panel 275's blind seat (2026-12-21): the paid sessions' plan, printed one line a session in run order,
# `<folder> <arm> <task> <replicate>`. Every arm (runner/arms/<arm>.spec.md, each held to the sha256 its
# <arm>.source names, no two the same bytes, arm S among them) times every task (runner/tasks.txt) times replicates
# 1..R; the list shuffled by random.Random(SEED), and each folder then named by eight hex digits drawn from the same
# generator, unique, so a folder's name carries no arm, no task and no place in the order. tools/make_sessions.sh
# makes the folders from this; nothing here writes.
# usage (from runner/): python3 -I tools/plan.py <replicates> <seed>
import hashlib, os, random, re, sys

runner = os.getcwd()
reps, seed = int(sys.argv[1]), int(sys.argv[2])
if reps < 1:
    sys.exit('plan: replicates must be at least 1')
adir = os.path.join(runner, 'arms')
arms = sorted(f[:-len('.spec.md')] for f in os.listdir(adir) if f.endswith('.spec.md') and not f.startswith('.'))
problems = []
seen = {}
for a in arms:
    if not re.fullmatch(r'[A-Za-z0-9][A-Za-z0-9_-]*', a) or a == 'preflight':
        problems.append(f'arm {a!r}: not a name an arm may take')
    p = os.path.join(adir, a + '.spec.md')
    digest = hashlib.sha256(open(p, 'rb').read()).hexdigest()
    src = os.path.join(adir, a + '.source')
    named = [l.split()[1] for l in open(src) if l.startswith('sha256 ')] if os.path.isfile(src) else []
    if named != [digest]:
        problems.append(f'arms/{a}.spec.md is not the one sha256 arms/{a}.source names')
    if digest in seen:
        problems.append(f'arms {seen[digest]} and {a} hold the same bytes')
    seen[digest] = a
if 'S' not in arms:
    problems.append('arm S (arms/S.spec.md) is missing')
tasks = [l.split()[0] for l in open(os.path.join(runner, 'tasks.txt')) if l.strip()]
if len(set(tasks)) != len(tasks) or not tasks:
    problems.append('tasks.txt names no task, or one twice')
if problems:
    for p in problems:
        print(p, file=sys.stderr)
    sys.exit(2)

cells = [(a, t, r) for a in arms for t in tasks for r in range(1, reps + 1)]
rng = random.Random(seed)
rng.shuffle(cells)
names = set()
for a, t, r in cells:
    while True:
        n = '%08x' % rng.getrandbits(32)
        if n not in names:
            break
    names.add(n)
    print(n, a, t, r)
