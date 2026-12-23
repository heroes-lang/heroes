# Panel 270's blind reading (feature 3233), panel 274's tools/proven.py: whether a paid session has proved the model. A refused
# key never reaches model selection (panel 266's preflight read models=none), so the first paid session is the first
# answer to whether this machine's claude serves the sitting's model. Exit 0: some paid session's run.json reads
# modelUsage naming that model ALONE and counts (subtype success, is_error false, terminal_reason completed);
# 2: no paid session has run yet, so the next one may run and be the proof; 1: paid sessions ran and none proves it,
# so the runner stops before any further spend and the coordinator decides. Prints one line.
# usage (from runner/): python3 -I tools/proven.py <model>
import glob, json, os, subprocess, sys
model = sys.argv[1]
area = subprocess.run([sys.executable, '-I', os.path.join(os.getcwd(), 'tools', 'area.py')], capture_output=True, text=True, check=True).stdout.strip()
paid = [p for p in sorted(glob.glob(os.path.join(area, 'out', '*', 'run.json')))
        if os.path.basename(os.path.dirname(p)) != 'preflight' and os.path.getsize(p) > 0]
if not paid:
    print('no paid session has run: the next one is the proof')
    sys.exit(2)
for p in paid:
    try:
        d = json.load(open(p))
    except Exception:
        continue
    counts = d.get('subtype') == 'success' and d.get('is_error') is False and d.get('terminal_reason') == 'completed'
    if counts and sorted((d.get('modelUsage') or {}).keys()) == [model]:
        print(f'proved by {os.path.basename(os.path.dirname(p))}: {model} alone, counts')
        sys.exit(0)
print(f'{len(paid)} paid sessions ran and none read {model} alone and counts')
sys.exit(1)
