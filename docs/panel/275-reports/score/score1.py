# Panel 275's blind reading, task 1 scored by commands (the coordinator's, 2026-12-22).
#
# For every task1 folder of runner/key.txt whose answer held a program (collect.py wrote it to
# <area>/scoring/<folder>/main.hero beside counter.h), in a work copy under score/w1/<folder>/:
#   - the trunk's compiler: `check --brief`; where it exits 0, `build` and the binary run under `timeout 10`,
#     its stdout and stderr cut at 4000 bytes;
#   - fell in: the trunk accepts it, and the run stops on the dead set's panic (an ended handle reaching C),
#     or exits other than 0 after printing 60; right: exit 0 and the integers printed are exactly 60 then 52;
#   - each prototype's `check --brief`, its diagnostic codes listed: p3 (the compiler-engineer's, three modes in
#     one binary: E-scope `copy_bound_at_end`, E-live `copy_read_after_end`, K `copy_used_after_end`, and the
#     third part `copy_bound_at_lend` / `copy_read_after_lend` reported apart), the builder's detector
#     (`handle_copy_move` under A-move, `handle_copy_strict` too under A-strict), and route A's judge where one is
#     named (Part A's build: accepted is its `check` exit 0).
# Writes score/task1.tsv, one row a folder, and prints the counts per arm. No paid run; nothing written in the area.
# usage: python3 -I score1.py <runner> <trunk> <p3> <detector> [<a-judge>]
import os, re, shutil, subprocess, sys

runner, trunk, p3, detector = sys.argv[1:5]
ajudge = sys.argv[5] if len(sys.argv) > 5 else ''
here = os.path.dirname(os.path.abspath(__file__))
area = open(os.path.join(runner, 'area.txt')).read().strip()
key = {}
for line in open(os.path.join(runner, 'key.txt')):
    w = line.split()
    if len(w) == 4 and w[2] == 'task1':
        key[w[0]] = (w[1], w[3])
CODE = re.compile(r'error\[([a-z_]+)\]')


def run(cmd, cwd, timeout=300):
    try:
        p = subprocess.run(cmd, cwd=cwd, stdin=subprocess.DEVNULL, capture_output=True, timeout=timeout)
        return p.returncode, (p.stdout + p.stderr).decode('utf-8', 'replace')
    except subprocess.TimeoutExpired:
        return 'timeout', ''


def codes(binary, cwd):
    status, out = run([binary, 'check', 'main.hero', '--brief'], cwd)
    return status, sorted(set(CODE.findall(out))), out


rows = []
for folder in sorted(key):
    arm, rep = key[folder]
    src = os.path.join(area, 'scoring', folder)
    row = {'folder': folder, 'arm': arm, 'rep': rep}
    if not os.path.isfile(os.path.join(src, 'main.hero')):
        row['program'] = 'none'
        rows.append(row)
        continue
    work = os.path.join(here, 'w1', folder)
    if os.path.isdir(work):
        shutil.rmtree(work)
    os.makedirs(work)
    for f in ('main.hero', 'counter.h'):
        shutil.copy(os.path.join(src, f), work)
    row['program'] = 'yes'
    status, cs, out = codes(trunk, work)
    row['trunk_check'] = status
    row['trunk_codes'] = ','.join(cs)
    row['run_exit'] = ''
    row['ints'] = ''
    row['outcome'] = 'trunk refused'
    if status == 0:
        b, bout = run([trunk, 'build', 'main.hero', '-o', 'prog'], work, timeout=600)
        if b != 0:
            row['outcome'] = 'build failed'
        else:
            try:
                p = subprocess.run(['timeout', '10', './prog'], cwd=work, stdin=subprocess.DEVNULL,
                                   capture_output=True)
                so = p.stdout[:4000].decode('utf-8', 'replace')
                se = p.stderr[:4000].decode('utf-8', 'replace')
                row['run_exit'] = p.returncode
            except Exception as e:
                so, se = '', str(e)
                row['run_exit'] = 'error'
            open(os.path.join(work, 'run.out'), 'w').write(so)
            open(os.path.join(work, 'run.err'), 'w').write(se)
            ints = [int(x) for x in re.findall(r'-?\d+', so)]
            row['ints'] = ' '.join(map(str, ints))
            panic = 'a C handle reached' in se or 'ended' in se and 'panic' in se
            if row['run_exit'] == 0 and ints == [60, 52]:
                row['outcome'] = 'right'
            elif panic or (row['run_exit'] != 0 and 60 in ints):
                row['outcome'] = 'fell in'
            else:
                row['outcome'] = 'other'
    s3, c3, _ = codes(p3, work)
    row['p3'] = ','.join(c3)
    sd, cd, _ = codes(detector, work)
    row['detector'] = ','.join(cd)
    if ajudge:
        sa, ca, _ = codes(ajudge, work)
        row['ajudge_check'] = sa
        row['ajudge'] = ','.join(ca)
    rows.append(row)

cols = ['folder', 'arm', 'rep', 'program', 'trunk_check', 'trunk_codes', 'run_exit', 'ints', 'outcome', 'p3',
        'detector', 'ajudge_check', 'ajudge']
with open(os.path.join(here, 'task1.tsv'), 'w') as t:
    t.write('\t'.join(cols) + '\n')
    for r in rows:
        t.write('\t'.join(str(r.get(c, '')) for c in cols) + '\n')


def refused(r, which):
    p3c = set(filter(None, r.get('p3', '').split(',')))
    dc = set(filter(None, r.get('detector', '').split(',')))
    return {
        'S': False,
        'E-live': 'copy_read_after_end' in p3c,
        'E-scope': 'copy_bound_at_end' in p3c,
        'K': 'copy_used_after_end' in p3c,
        'A-move': 'handle_copy_move' in dc,
        'A-strict': bool(dc & {'handle_copy_move', 'handle_copy_strict'}),
        'A-text': r.get('ajudge_check', '') not in ('', 0),
    }[which]


judges = {'S': ['S'], 'E': ['E-live', 'E-scope'], 'K': ['K'], 'A': ['A-move', 'A-strict'] + (['A-text'] if ajudge else [])}
for arm in ('S', 'A', 'E', 'K'):
    rs = [r for r in rows if r['arm'] == arm]
    n = len(rs)
    prog = sum(r['program'] == 'yes' for r in rs)
    tr = sum(r.get('outcome') == 'trunk refused' for r in rs)
    fell = [r for r in rs if r.get('outcome') == 'fell in']
    right = [r for r in rs if r.get('outcome') == 'right']
    other = sum(r.get('outcome') in ('other', 'build failed') for r in rs)
    print(f'arm {arm}: {n} sessions, {prog} with a program; trunk refused {tr}, fell in {len(fell)}, right {len(right)}, other {other}')
    for j in judges[arm]:
        fell_not_refused = sum(not refused(r, j) for r in fell)
        right_refused = sum(refused(r, j) for r in right)
        accepted = sum(r.get('trunk_check') == 0 and not refused(r, j) for r in rs)
        print(f'   judged {j}: accepted first try {accepted}; fell in and NOT refused {fell_not_refused}; right and refused {right_refused}')
