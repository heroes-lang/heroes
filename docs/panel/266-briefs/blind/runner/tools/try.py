# Panel 267: reads a reader's try from its report and runs it with the round's compiler, as a POSIX shell would.
# The report is out/<label>/report-<stage>.md where the session wrote report.md, else run<stage>.json's `result`.
# The try is the first fenced code block after the field's name (`first_try` or `second_try`); it must hold one
# command line, a leading `$ ` taken off. It is split by shlex's POSIX rules (what `sh` does with quotes and
# backslashes) and run WITHOUT a shell, the compiler in place of `heroes`, in a fresh folder holding a copy of
# args.hero, stdout and stderr merged in the order written, as a terminal shows them. A line holding a shell operator,
# a substitution, or a first word other than `heroes` is not run, and said so: it is read by hand.
# Writes out/<label>/try<N>.json (the line, its words, the status, the output, the verdict) and prints one line.
# Exit: 0 the try ran exactly the one test; 1 it did not (a second try is owed after the first); 3 not run.
# usage (from runner/): python3 -I tools/try.py <label> <1|2> <compiler>
import json, os, re, shlex, shutil, subprocess, sys
label, n, compiler = sys.argv[1], sys.argv[2], os.path.abspath(sys.argv[3])
area = os.path.dirname(os.getcwd())
out = os.path.join(area, 'out', label)
stage = 'run' if n == '1' else 'run2'
field = 'first_try' if n == '1' else 'second_try'
WANT = 'ok   "--help is the help"\n1 test, all passed\n'
rec = {'label': label, 'try': int(n), 'field': field}

def done(code, verdict):
    rec['verdict'] = verdict
    json.dump(rec, open(os.path.join(out, f'try{n}.json'), 'w'), indent=1)
    print(f"{label} try{n}: {verdict}; line {rec.get('line')!r}; status {rec.get('status')}")
    sys.exit(code)

text = None
rp = os.path.join(out, f'report-{stage}.md')
if os.path.isfile(rp) and field in open(rp).read():
    text, rec['source'] = open(rp).read(), f'report-{stage}.md'
else:
    try:
        r = json.load(open(os.path.join(out, stage + '.json'))).get('result') or ''
    except Exception:
        r = ''
    if field in r:
        text, rec['source'] = r, f'{stage}.json result'
if text is None:
    done(3, f'no `{field}` found: read by hand')
at = text.find(field)
m = re.search(r'```[^\n]*\n(.*?)```', text[at:], re.S)
if not m:
    done(3, f'no fenced block after `{field}`: read by hand')
lines = [l.strip() for l in m.group(1).splitlines() if l.strip() and not l.strip().startswith('#')]
lines = [l[2:] if l.startswith('$ ') else l for l in lines]
if len(lines) != 1:
    rec['lines'] = lines
    done(3, f'{len(lines)} command lines in the block: read by hand')
line = lines[0].strip()
rec['line'] = line
try:
    words = shlex.split(line, posix=True)
except ValueError as e:
    done(3, f'sh would not parse it ({e}): read by hand')
rec['words'] = words
if re.search(r'[`]|\$\(|\$\{|\$[A-Za-z]', line) or any(w in ('&&', '||', ';', '|', '&', '>', '<', '>>', '2>&1') for w in words):
    done(3, 'a shell operator or substitution: read by hand')
if not words or os.path.basename(words[0]) != 'heroes':
    done(3, 'its first word is not heroes: read by hand')
d = os.path.join(out, f'try{n}')
if os.path.exists(d):
    shutil.rmtree(d)
os.makedirs(d)
shutil.copyfile(os.path.join(area, 'inputs', 'args.hero'), os.path.join(d, 'args.hero'))
p = subprocess.run([compiler] + words[1:], cwd=d, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                   env={'PATH': '/usr/bin:/bin:/usr/sbin:/sbin:/opt/homebrew/bin', 'HOME': d, 'LANG': 'en_US.UTF-8'},
                   timeout=600)
rec['status'] = p.returncode
rec['output'] = p.stdout.decode('utf-8', 'replace')
rec['area_path_in_output'] = area in rec['output']
if p.returncode == 0 and rec['output'] == WANT:
    done(0, 'ran exactly the one test')
done(1, 'refused' if p.returncode != 0 else 'accepted, but not exactly the one test')
