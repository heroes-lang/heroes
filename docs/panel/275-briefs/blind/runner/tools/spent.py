# The USD spent so far by panel 275's blind seat: the sum of total_cost_usd over every out/<label>/run.json, the
# preflight's included. Panel 274's tools/spent.py, with one change (2026-12-21): every session of this sitting has
# the one cap run.sh's `CAP=` line gives (1.00), read from run.sh itself so the two cannot drift, and arms.txt is
# gone; so a run.json that is empty (a session killed before it wrote, or still writing) counts that cap, never 0,
# since its cost is not known.
# An unreadable run.json, or a run.sh with no `CAP=` line, stops the runner (exit 2).
# usage (from runner/): python3 -I tools/spent.py
import glob, json, os, re, sys
runner = os.getcwd()
area = open(os.path.join(runner, 'area.txt')).read().strip()
caps = [m.group(1) for m in re.finditer(r'^CAP=([0-9]+(?:\.[0-9]+)?)$', open(os.path.join(runner, 'run.sh')).read(), re.M)]
if len(caps) != 1:
    print(f'run.sh holds {len(caps)} `CAP=` lines, not one', file=sys.stderr)
    sys.exit(2)
cap = float(caps[0])
total = 0.0
for p in sorted(glob.glob(os.path.join(area, 'out', '*', 'run*.json'))):
    label = os.path.basename(os.path.dirname(p))
    if os.path.getsize(p) == 0:
        if label == 'preflight':
            continue  # its key is refused by design; its cost is held to 0 by the runner itself
        total += cap
        continue
    try:
        total += float(json.load(open(p)).get('total_cost_usd', 0) or 0)
    except Exception as e:
        print(f'unreadable {p}: {e}', file=sys.stderr)
        sys.exit(2)
print(f'{total:.6f}')
