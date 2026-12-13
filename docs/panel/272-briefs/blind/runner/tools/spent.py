# The USD spent so far: the sum of total_cost_usd over every out/<label>/run*.json, the preflight's included.
# An unreadable run.json counts as its cap would not be known, so it stops the runner (exit 2).
# usage (from runner/): python3 -I tools/spent.py
import glob, json, os, sys
area = os.path.dirname(os.getcwd())
total = 0.0
for p in sorted(glob.glob(os.path.join(area, 'out', '*', 'run*.json'))):
    if os.path.getsize(p) == 0:
        continue  # a session still writing, or one killed before it wrote; its cost is unknown, said by after.py
    try:
        total += float(json.load(open(p)).get('total_cost_usd', 0) or 0)
    except Exception as e:
        print(f'unreadable {p}: {e}', file=sys.stderr)
        sys.exit(2)
print(f'{total:.6f}')
