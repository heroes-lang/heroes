# Whether a paid session has proved the model: a refused key never reaches model selection, so the first paid
# session is the first answer. Exit 0: some session counts and read that model ALONE; 2: none has run yet, so the
# next is the proof; 1: sessions ran and none proves it, and the runner stops.
# usage: python3 -I tools/proven.py <model>
import glob, json, os, sys
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common
paid = [p for p in sorted(glob.glob(os.path.join(common.area, 'out', '*', 'run.json'))) if '/preflight/' not in p]
if not paid:
    print('no paid session has run: the next one is the proof')
    sys.exit(2)
for p in paid:
    try:
        d = json.load(open(p))
    except Exception:
        continue
    if common.counts(d) and sorted((d.get('modelUsage') or {}).keys()) == [sys.argv[1]]:
        print(f'proved by {os.path.basename(os.path.dirname(p))}: {sys.argv[1]} alone')
        sys.exit(0)
print(f'{len(paid)} paid sessions ran and none read {sys.argv[1]} alone and counts')
sys.exit(1)
