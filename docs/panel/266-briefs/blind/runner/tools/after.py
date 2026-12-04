# After one stage of one session: one line, the label and stage, the CLI's exit, subtype, is_error,
# terminal_reason, cost, models, whether report.md stands, and the verdict `counts` (subtype success, is_error false,
# terminal_reason completed, all three) or `does not count`. Snapshots report.md, where it stands, to
# out/<label>/report-<stage>.md, so a second stage that rewrites it leaves the first's.
# usage (from runner/): python3 -I tools/after.py <label> <stage: run|run2> <exit status>
import json, os, shutil, sys
label, stage, status = sys.argv[1], sys.argv[2], sys.argv[3]
area = os.path.dirname(os.getcwd())
out = os.path.join(area, 'out', label)
rep = os.path.join(area, 's', label, 'report.md')
p = os.path.join(out, stage + '.json')
try:
    d = json.load(open(p))
except Exception as e:
    print(f'{label} {stage} exit={status} run.json unreadable ({e}): does not count')
    sys.exit(0)
has_report = os.path.isfile(rep)
if has_report:
    shutil.copyfile(rep, os.path.join(out, f'report-{stage}.md'))
counts = d.get('subtype') == 'success' and d.get('is_error') is False and d.get('terminal_reason') == 'completed'
models = ','.join(sorted((d.get('modelUsage') or {}).keys())) or 'none'
print(f"{label} {stage} exit={status} subtype={d.get('subtype')} is_error={d.get('is_error')} "
      f"terminal_reason={d.get('terminal_reason')} cost={d.get('total_cost_usd')} models={models} "
      f"turns={d.get('num_turns')} denials={len(d.get('permission_denials') or [])} report.md={'yes' if has_report else 'no'} "
      f"session={d.get('session_id')} {'counts' if counts else 'does not count'}")
