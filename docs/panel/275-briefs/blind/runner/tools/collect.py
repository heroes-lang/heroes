# After the paid run, panel 275's blind seat (2026-12-21): one row a folder, in run order (order.txt), new for this
# sitting. Each row: the folder, its arm, task and replicate (key.txt), run.json's subtype, is_error and
# terminal_reason, the verdict (`counts` where all three are success, false and completed), the cost, the models,
# the `context` line of its answer, and for task1 what was extracted. The answer is out/<folder>/answer.md as
# tools/after.py wrote it (report.md where the session wrote one, else run.json's `result`).
#
# TASK 1, extraction only, no compiler run: the answer's fenced code blocks that hold a line opening
# `function main` are its programs; the first is written to <area>/scoring/<folder>/main.hero beside a copy of
# task1's counter.h, and any further one to main-2.hero, main-3.hero, ..., the row saying how many there were. An
# answer with no such block is said (`no fenced program`). The scoring folder stands in the area and not in the
# lane, so no session's program becomes a `.hero` file of a git tree that hooks and suites judge.
#
# Writes the table to runner/collect.tsv and prints it, then a count per arm and task.
# usage (from runner/): python3 -I tools/collect.py   (tools/collect.sh runs it)
import json, os, re, shutil, sys
runner = os.getcwd()
briefs = os.path.normpath(os.path.join(runner, '..', '..'))
area = open(os.path.join(runner, 'area.txt')).read().strip()
key = {}
for line in open(os.path.join(runner, 'key.txt')):
    w = line.split()
    if len(w) == 4:
        key[w[0]] = tuple(w[1:])
order_path = os.path.join(runner, 'order.txt')
if not os.path.isfile(order_path):
    sys.exit('collect: no order.txt, so no paid folder to collect')
order = [l.strip() for l in open(order_path) if l.strip()]
tasks = {}
for line in open(os.path.join(runner, 'tasks.txt')):
    w = line.split()
    if w:
        tasks[w[0]] = {pair.split('=', 1)[0]: pair.split('=', 1)[1] for pair in w[1:]}
OPEN = re.compile(r'^( {0,3})(`{3,}|~{3,})(.*)$')


def fenced(text):
    """The fenced code blocks of a Markdown text, CommonMark's rule: a closing fence is the opening's character, at
    least as long, with nothing after it but spaces; a block left open runs to the end."""
    blocks, lines, i = [], text.splitlines(), 0
    while i < len(lines):
        m = OPEN.match(lines[i])
        if not m or (m.group(2)[0] == '`' and '`' in m.group(3)):
            i += 1
            continue
        indent, fence = len(m.group(1)), m.group(2)
        body = []
        i += 1
        while i < len(lines):
            c = re.match(r'^ {0,3}(`{3,}|~{3,})\s*$', lines[i])
            if c and c.group(1)[0] == fence[0] and len(c.group(1)) >= len(fence):
                break
            l = lines[i]
            k = 0
            while k < indent and k < len(l) and l[k] == ' ':
                k += 1
            body.append(l[k:])
            i += 1
        blocks.append('\n'.join(body) + '\n')
        i += 1
    return blocks


def context_line(text):
    """The answer's `context` field: the last line that opens with the word `context` once list marks, heading marks,
    emphasis and code marks are taken off, its text after the colon, or the next non-empty line where it is a
    heading alone."""
    lines = text.splitlines()
    hit = None
    for i, l in enumerate(lines):
        s = l.strip().lstrip('-*#>+ ').replace('`', '').replace('*', '').strip()
        m = re.match(r'(?i)context\b\s*(?::|$)(.*)$', s)
        if m:
            hit = (i, m.group(1).strip())
    if hit is None:
        return 'no context line'
    i, rest = hit
    if not rest:
        rest = next((l.strip() for l in lines[i + 1:] if l.strip()), '')
    rest = ' '.join(rest.split())
    return (rest[:300] + ('...' if len(rest) > 300 else '')) or 'empty'


rows = []
summary = {}
for label in order:
    arm, task, rep = key.get(label, ('?', '?', '?'))
    s = summary.setdefault((arm, task), {'folders': 0, 'run': 0, 'counts': 0, 'cost': 0.0, 'programs': 0, 'context-yes?': 0})
    s['folders'] += 1
    out = os.path.join(area, 'out', label)
    p = os.path.join(out, 'run.json')
    row = {'folder': label, 'arm': arm, 'task': task, 'rep': rep}
    if not os.path.isfile(p):
        row['state'] = 'not run'
        rows.append(row)
        continue
    try:
        d = json.load(open(p))
    except Exception as e:
        row['state'] = f'run.json unreadable ({type(e).__name__})'
        rows.append(row)
        continue
    s['run'] += 1
    counts = d.get('subtype') == 'success' and d.get('is_error') is False and d.get('terminal_reason') == 'completed'
    s['counts'] += 1 if counts else 0
    cost = float(d.get('total_cost_usd') or 0)
    s['cost'] += cost
    row.update(state='run', subtype=d.get('subtype'), is_error=d.get('is_error'), terminal_reason=d.get('terminal_reason'),
               verdict='counts' if counts else 'does not count', cost=f'{cost:.6f}',
               models=','.join(sorted((d.get('modelUsage') or {}).keys())) or 'none')
    a = os.path.join(out, 'answer.md')
    answer = open(a, errors='replace').read() if os.path.isfile(a) else ''
    row['context'] = context_line(answer) if answer else 'no answer'
    if re.match(r'(?i)\W*yes\b', row['context']):
        s['context-yes?'] += 1
    if task == 'task1':
        progs = [b for b in fenced(answer) if re.search(r'^\s*function\s+main\b', b, re.M)]
        if not progs:
            row['program'] = f'no fenced program ({len(fenced(answer))} fenced blocks, none holding `function main`)'
        else:
            dest = os.path.join(area, 'scoring', label)
            os.makedirs(dest, exist_ok=True)
            for n, prog in enumerate(progs, 1):
                name = 'main.hero' if n == 1 else f'main-{n}.hero'
                target = os.path.join(dest, name)
                if not os.path.isfile(target) or open(target).read() != prog:
                    open(target, 'w').write(prog)
            shutil.copyfile(os.path.join(briefs, tasks['task1']['counter.h']), os.path.join(dest, 'counter.h'))
            s['programs'] += 1
            row['program'] = f'scoring/{label}/main.hero' + (f' (+{len(progs) - 1} more: main-2.hero..)' if len(progs) > 1 else '')
    rows.append(row)

cols = ['folder', 'arm', 'task', 'rep', 'state', 'subtype', 'is_error', 'terminal_reason', 'verdict', 'cost', 'models',
        'context', 'program']
with open(os.path.join(runner, 'collect.tsv'), 'w') as f:
    f.write('\t'.join(cols) + '\n')
    for r in rows:
        f.write('\t'.join(str(r.get(c, '')).replace('\t', ' ') for c in cols) + '\n')
print(open(os.path.join(runner, 'collect.tsv')).read(), end='')
print()
total = 0.0
for (arm, task), s in sorted(summary.items()):
    total += s['cost']
    print(f"arm {arm} {task}: {s['folders']} folders, {s['run']} run, {s['counts']} count, {s['cost']:.6f} USD"
          + (f", {s['programs']} programs extracted" if task == 'task1' else '')
          + f", {s['context-yes?']} context lines opening `yes` (read every context line, not this count)")
print(f'{total:.6f} USD over the paid folders; the table is runner/collect.tsv, the programs {os.path.join(area, "scoring")}/')
