# Panel 263's blind reading: key.sh's output summarised, one row per (level, program): the runs, the classes each run
# reads as (RUNS: exit 0; ABORTS<words>: exit 134 or 99 with the first eight words of its panic or canary line;
# OTHER: anything else), and how many distinct outputs (numbers normalised).
# usage: python3 -I keysum.py <key-output>...
import re, sys
rows = {}
order = [f'p{i}' for i in range(1, 12)] + [f'q{i}' for i in range(1, 10)]
for path in sys.argv[1:]:
    for line in open(path, errors='replace'):
        m = re.match(r'^(\S+) (\S+) ([pq]\d+) run(\d+) EXIT (\S+) :: (.*)$', line.rstrip('\n'))
        if not m:
            continue
        tag, lv, prog, _, code, body = m.groups()
        norm = re.sub(r'\d+', 'N', body)
        if code == '0':
            cls = 'RUNS'
        else:
            w = re.search(r'(panic: |canary: |sanitizer|ERROR: AddressSanitizer: )(.*?)(\||$)', body)
            words = ' '.join(w.group(2).split()[:8]) if w else body[:60]
            cls = f'EXIT{code}<{words}>'
        r = rows.setdefault((lv, prog), {'n': 0, 'cls': {}, 'outs': set(), 'first': body})
        r['n'] += 1
        r['cls'][cls] = r['cls'].get(cls, 0) + 1
        r['outs'].add(norm)
for (lv, prog), r in sorted(rows.items(), key=lambda k: (order.index(k[0][1]), k[0][0])):
    cls = '; '.join(f'{k} x{v}' for k, v in sorted(r['cls'].items()))
    print(f"{prog:4} {lv:4} runs={r['n']} distinct={len(r['outs'])} :: {cls}")
