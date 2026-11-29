# Panel 264's blind reading: summarise key.sh's output, one row per (tag, level, program): the runs, how many
# distinct outputs (pid, addresses and `(N)` counts normalised), and the class each run reads as:
#   RUNS      exit 0
#   BEFORE    exit 134, a panic naming `<program>.answer was called` (the callback refused at its call)
#   RETURN    exit 134, a panic saying a signal handler of C's returned after it was judged left
#   OTHER     anything else, printed whole
# usage: python3 -I keysum.py <key-output>...
import re, sys
rows = {}
for path in sys.argv[1:]:
    for line in open(path, errors='replace'):
        m = re.match(r'^(\S+) (\S+) (p\d+) run(\d+) EXIT (\S+) :: (.*)$', line.rstrip('\n'))
        if not m:
            continue
        tag, lv, prog, _, code, body = m.groups()
        norm = re.sub(r'0x[0-9a-f]+', 'ADDR', body)
        norm = re.sub(r'==\d+==', '==PID==', norm)
        norm = re.sub(r'\(\d+\)', '(N)', norm)
        if code == '0':
            cls = 'RUNS'
        elif code == '134' and re.search(r'panic: \S+\.answer was called', body):
            cls = 'BEFORE'
        elif code == '134' and 'returned after this runtime had judged it left' in body:
            cls = 'RETURN'
        else:
            cls = 'OTHER'
        r = rows.setdefault((tag, lv, prog), {'n': 0, 'cls': set(), 'outs': set(), 'first': norm})
        r['n'] += 1
        r['cls'].add(cls)
        r['outs'].add(norm)
for (tag, lv, prog), r in sorted(rows.items(), key=lambda k: (k[0][0], k[0][1], int(k[0][2][1:]))):
    lines_before = r['first'].split('|panic:')[0] if 'panic:' in r['first'] else r['first']
    print(f"{tag} {lv:4} {prog:4} runs={r['n']} classes={','.join(sorted(r['cls']))} distinct={len(r['outs'])} :: {r['first'][:150]}")
