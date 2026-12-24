# After one session: one line, and the answer, run.json's `result` (the session has no tool that writes), into
# out/<label>/answer.md. run.json, run.err and answer.md are then copied into docs/panel/278-reports/blind-runs/<label>/,
# the main checkout's path and the home folder's replaced there by `<root>` and `~`, so that a sweep of the area
# loses no reading and no personal path reaches a file somebody may commit. No line names the session's arm.
# usage: python3 -I tools/after.py <label> <exit status>
import os, sys
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common
label, status = sys.argv[1], sys.argv[2]
out = os.path.join(common.area, 'out', label)
dest = os.path.join(common.reports, 'blind-runs', label)
os.makedirs(dest, exist_ok=True)
d = common.said(label) or {}
open(os.path.join(out, 'answer.md'), 'w').write(d.get('result') or '')
for f in ('run.json', 'run.err', 'answer.md'):
    p = os.path.join(out, f)
    if os.path.isfile(p):
        t = open(p, errors='replace').read().replace(common.root, '<root>').replace(os.path.expanduser('~'), '~')
        open(os.path.join(dest, f), 'w').write(t)
if not d:
    print(f'{label} run exit={status} run.json unreadable: does not count')
    sys.exit(0)
models = ','.join(sorted((d.get('modelUsage') or {}).keys())) or 'none'
print(f"{label} run exit={status} subtype={d.get('subtype')} is_error={d.get('is_error')} "
      f"terminal_reason={d.get('terminal_reason')} cost={d.get('total_cost_usd')} models={models} "
      f"turns={d.get('num_turns')} denials={len(d.get('permission_denials') or [])} answer={len(d.get('result') or '')} characters "
      f"session={d.get('session_id')} {'counts' if common.counts(d) else 'does not count'}")
