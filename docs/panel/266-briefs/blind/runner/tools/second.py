# Panel 267: the second prompt for a reader whose first try did not run exactly the one test: the template
# briefs/second-267.tmpl, its {STATUS} and {OUTPUT} the first try's exact status and output (a newline added where the
# output ends without one, so the fence closes on its own line). Writes out/<label>/prompt2.txt and prints nothing.
# usage (from runner/): python3 -I tools/second.py <label>
import json, os, sys
label = sys.argv[1]
area = os.path.dirname(os.getcwd())
t = json.load(open(os.path.join(area, 'out', label, 'try1.json')))
o = t['output'] if t['output'].endswith('\n') or t['output'] == '' else t['output'] + '\n'
s = open('briefs/second-267.tmpl').read().replace('{STATUS}', str(t['status'])).replace('{OUTPUT}', o)
open(os.path.join(area, 'out', label, 'prompt2.txt'), 'w').write(s.rstrip('\n'))
