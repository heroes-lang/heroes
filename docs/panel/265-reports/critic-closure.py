import os, re, sys, subprocess
root = sys.argv[1]
os.chdir(root)
files = subprocess.run(['git','ls-files','compiler/*.hero'],capture_output=True,text=True).stdout.split()
uses = {}
for f in files:
    m = f[len('compiler/'):-len('.hero')]
    us = []
    for line in open(f, encoding='utf-8'):
        mm = re.match(r'^use\s+(\S+)', line)
        if mm: us.append(mm.group(1))
    uses[m] = us
starts = [m for m in uses if m.startswith('ir/')] + (['ir'] if 'ir' in uses else [])
if len(sys.argv) > 2 and sys.argv[2] == 'dir-only':
    starts = [m for m in uses if m.startswith('ir/')]
seen = {}; queue = [(s, None) for s in starts]
while queue:
    m, parent = queue.pop(0)
    if m in seen: continue
    seen[m] = parent
    for u in uses.get(m, []):
        if u not in seen: queue.append((u, m))
emit = sorted(m for m in seen if m.startswith('emit/'))
print('modules in closure', len(seen), 'emit/ modules reached', len(emit))
for e in emit[:10]:
    chain = [e]; p = seen[e]
    while p: chain.append(p); p = seen[p]
    print(' <- '.join(chain))
missing = sorted({u for m in seen for u in uses.get(m,[]) if u not in uses})
print('unresolved use targets', missing[:10])
print('dirs reached', sorted({m.split('/')[0] if '/' in m else '(top)' for m in seen}))
