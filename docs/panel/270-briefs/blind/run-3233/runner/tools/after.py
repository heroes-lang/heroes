# After one session of panel 270's blind reading (feature 3233): panel 274's tools/after.py, but that the copies go to
# docs/panel/270-reports/blind-runs/<label>/ and pass through tools/plain.py, so no path of this machine is in them;
# the area keeps the bytes as the CLI wrote them. One line: the label, the CLI's exit, subtype, is_error,
# terminal_reason, cost, models, whether report.md stands, where the answer was read from, and the verdict `counts`
# (subtype success, is_error false, terminal_reason completed, all three) or `does not count`. The answer is report.md
# where one stands, else run.json's `result`.
# usage (from runner/): python3 -I tools/after.py <label> <exit status>
import json, os, shutil, subprocess, sys
label, status = sys.argv[1], sys.argv[2]
runner = os.getcwd()
area = subprocess.run([sys.executable, '-I', os.path.join(runner, 'tools', 'area.py')], capture_output=True, text=True, check=True).stdout.strip()
reports = os.path.normpath(os.path.join(runner, '..', '..', '..', '..', '270-reports'))
def copy(a, b):
    said = subprocess.run([sys.executable, '-I', os.path.join(runner, 'tools', 'plain.py')], input=open(a, errors='replace').read(), capture_output=True, text=True, check=True).stdout
    open(b, 'w').write(said)
out = os.path.join(area, 'out', label)
rep = os.path.join(area, 's', label, 'report.md')
p = os.path.join(out, 'run.json')
dest = os.path.join(reports, 'blind-runs', label)
os.makedirs(dest, exist_ok=True)
for f in ('run.json', 'run.err'):
    if os.path.isfile(os.path.join(out, f)):
        copy(os.path.join(out, f), os.path.join(dest, f))
try:
    d = json.load(open(p))
except Exception as e:
    print(f'{label} run exit={status} run.json unreadable ({e}): does not count')
    sys.exit(0)
has_report = os.path.isfile(rep)
if has_report:
    shutil.copyfile(rep, os.path.join(out, 'report-run.md'))
    answer, source = open(rep, errors='replace').read(), 'report.md'
else:
    answer, source = (d.get('result') or ''), ('result' if d.get('result') else 'none')
open(os.path.join(out, 'answer.md'), 'w').write(answer)
for f in ('answer.md',) + (('report-run.md',) if has_report else ()):
    copy(os.path.join(out, f), os.path.join(dest, f))
counts = d.get('subtype') == 'success' and d.get('is_error') is False and d.get('terminal_reason') == 'completed'
models = ','.join(sorted((d.get('modelUsage') or {}).keys())) or 'none'
print(f"{label} run exit={status} subtype={d.get('subtype')} is_error={d.get('is_error')} "
      f"terminal_reason={d.get('terminal_reason')} cost={d.get('total_cost_usd')} models={models} "
      f"turns={d.get('num_turns')} denials={len(d.get('permission_denials') or [])} report.md={'yes' if has_report else 'no'} "
      f"answer={source} session={d.get('session_id')} {'counts' if counts else 'does not count'}")
