# The USD spent so far by panel 270's blind reading (feature 3233): the sum of total_cost_usd over every
# out/<label>/run.json, the preflight's included; panel 274's tools/spent.py. A run.json that is empty counts its arm's
# CAP, never 0, since its cost is not known; an unreadable one stops the runner (exit 2).
# usage (from runner/): python3 -I tools/spent.py
import glob, json, os, subprocess, sys
runner = os.getcwd()
area = subprocess.run([sys.executable, '-I', os.path.join(runner, 'tools', 'area.py')], capture_output=True, text=True, check=True).stdout.strip()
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
