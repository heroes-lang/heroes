# After one session of panel 275's blind seat (2026-12-21): one line, the label, the CLI's exit, subtype, is_error,
# terminal_reason, cost, models, whether report.md stands, where the answer was read from, and the verdict
# `counts` (subtype success, is_error false, terminal_reason completed, all three) or `does not count`.
# Panel 274's tools/after.py, its one change the folder the readings are copied into, 275-reports/blind-runs/:
# - THE ANSWER: under the runner's flags no session of panel 266 and none of panel 274 wrote report.md (11 of 11
#   and 32 of 32, their run.logs), so the answer is the session's report.md where one stands, else run.json's
#   `result`, the final answer the brief asks for when report.md cannot be written; it is written to
#   out/<label>/answer.md, and report.md, where it stands, is kept as out/<label>/report-run.md;
# - THE COPY: out/<label>/run.json, run.err and answer.md are copied at once into
#   docs/panel/275-reports/blind-runs/<label>/, run.json and run.err even where run.json cannot be read, so a sweep
#   of the area after a long stall loses no reading (panel 274's critic, F26); a copy that fails exits non-zero, and
#   the runner stops on it.
# usage (from runner/): python3 -I tools/after.py <label> <exit status>
import json, os, shutil, sys
label, status = sys.argv[1], sys.argv[2]
runner = os.getcwd()
area = open(os.path.join(runner, 'area.txt')).read().strip()
reports = os.path.normpath(os.path.join(runner, '..', '..', '..', '275-reports'))
out = os.path.join(area, 'out', label)
rep = os.path.join(area, 's', label, 'report.md')
p = os.path.join(out, 'run.json')
dest = os.path.join(reports, 'blind-runs', label)
os.makedirs(dest, exist_ok=True)
for f in ('run.json', 'run.err'):
    if os.path.isfile(os.path.join(out, f)):
        shutil.copyfile(os.path.join(out, f), os.path.join(dest, f))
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
    shutil.copyfile(os.path.join(out, f), os.path.join(dest, f))
counts = d.get('subtype') == 'success' and d.get('is_error') is False and d.get('terminal_reason') == 'completed'
models = ','.join(sorted((d.get('modelUsage') or {}).keys())) or 'none'
print(f"{label} run exit={status} subtype={d.get('subtype')} is_error={d.get('is_error')} "
      f"terminal_reason={d.get('terminal_reason')} cost={d.get('total_cost_usd')} models={models} "
      f"turns={d.get('num_turns')} denials={len(d.get('permission_denials') or [])} report.md={'yes' if has_report else 'no'} "
      f"answer={source} session={d.get('session_id')} {'counts' if counts else 'does not count'}")
