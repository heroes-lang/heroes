# The USD spent so far: the sum of total_cost_usd over every out/*/run.json, the runs put aside to be repeated
# included. A run.json that is empty or unreadable (a session killed before it wrote) counts the session's whole
# cap, never 0, since its cost is not known; the preflight's alone, whose key is refused by design, counts 0.
# usage: python3 -I tools/spent.py
import glob, json, os, sys
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common
total = 0.0
for p in sorted(glob.glob(os.path.join(common.area, 'out', '*', 'run.json'))):
    label = os.path.basename(os.path.dirname(p))
    try:
        cost = json.load(open(p))['total_cost_usd']
        total += float(cost)
    except Exception:
        total += 0.0 if label == 'preflight' else common.CAP
print(f'{total:.6f}')
