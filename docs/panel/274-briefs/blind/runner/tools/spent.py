# The USD spent so far by panel 274's blind seat: the sum of total_cost_usd over every out/<label>/run.json, the
# preflight's included. Panel 266's tools/spent.py, its area read from runner/area.txt (2026-12-21), and one change:
# a run.json that is empty (a session killed before it wrote, or still writing) counts its arm's CAP from
# runner/arms.txt, the most `--max-budget-usd` let it spend, never 0, since its cost is not known.
# An unreadable run.json stops the runner (exit 2).
# usage (from runner/): python3 -I tools/spent.py
import glob, json, os, sys
runner = os.getcwd()
area = open(os.path.join(runner, 'area.txt')).read().strip()
caps = {w[0]: float(w[1]) for w in (l.split() for l in open(os.path.join(runner, 'arms.txt'))) if w}
key = dict(l.split() for l in open(os.path.join(runner, 'key.txt')) if l.strip())
total = 0.0
for p in sorted(glob.glob(os.path.join(area, 'out', '*', 'run*.json'))):
    label = os.path.basename(os.path.dirname(p))
    if os.path.getsize(p) == 0:
        if label == 'preflight':
            continue  # its key is refused by design; its cost is held to 0 by the runner itself
        total += caps[key[label]]
        continue
    try:
        total += float(json.load(open(p)).get('total_cost_usd', 0) or 0)
    except Exception as e:
        print(f'unreadable {p}: {e}', file=sys.stderr)
        sys.exit(2)
print(f'{total:.6f}')
