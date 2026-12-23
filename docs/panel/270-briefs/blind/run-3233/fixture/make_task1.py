# Panel 270's blind task 1, re-keyed (feature 3233): makes the program's folder with its package placed, the
# folder the two compilers of README.md read. The package is the `strings` module of the tree's own library and
# the modules it names, one parameter of one function carrying a mark no release reads, `shared`; its listing,
# sum, tree key and record are written as the compiler reads them, and the compiler holds each to its digest
# (an edited tree or record gets no note, or says so), so a mistake here would show in its words.
# With a fourth argument `plain` the mark is left out: the program then checks at exit 0, so the mark is the one
# thing refused.
# usage: python3 -I make_task1.py <the program's folder, holding main.hero> <library's files/> <out> [plain]
import hashlib, os, re, shutil, sys
program, lib, out = sys.argv[1], sys.argv[2], sys.argv[3]
plain = sys.argv[4:] == ['plain']
NAME, VERSION = 'textkit', '0.2.0'
# the closure of `strings` in the library, as its modules' `use` lines name it
seen, todo = [], ['strings']
while todo:
    m = todo.pop()
    if m in seen: continue
    seen.append(m)
    for l in open(os.path.join(lib, m + '.hero')):
        g = re.match(r'use ([a-z0-9_/]+)', l)
        if g: todo.append(g.group(1))
tree = os.path.join(out, 'built')
shutil.rmtree(out, ignore_errors=True)
for m in sorted(seen):
    os.makedirs(os.path.dirname(os.path.join(tree, m)), exist_ok=True)
    shutil.copyfile(os.path.join(lib, m + '.hero'), os.path.join(tree, m + '.hero'))
# the later form: a mark after a parameter's type, which no release reads
p = os.path.join(tree, 'strings.hero')
s = open(p).read()
old, new = 'function lines(s: str)', 'function lines(s: str shared)'
assert s.count(old) == 1, s.count(old)
if not plain:
    open(p, 'w').write(s.replace(old, new))
def sums(b): return 'sha384-' + hashlib.sha384(b).hexdigest() + ' sha3-384-' + hashlib.sha3_384(b).hexdigest()
def listing(d):
    fs = [os.path.relpath(os.path.join(r, f), d) for r, _, n in os.walk(d) for f in n]
    fs.sort(key=lambda s: s.encode())
    return ''.join(sums(open(os.path.join(d, f), 'rb').read()).replace('sha3-384-', '').replace('sha384-', '') + '  ' + f + '\n' for f in fs)
sum_ = sums(listing(tree).encode())
key = NAME + '@' + VERSION + '-' + hashlib.sha256(('index\n\n' + NAME + '\n' + VERSION + '\n' + sum_ + '\n').encode()).hexdigest()[:16]
app = os.path.join(out, 'app')
os.makedirs(os.path.join(app, 'heroes.packages'))
os.rename(tree, os.path.join(app, 'heroes.packages', key))
lines = '0.7.0 refuses\n0.8.0 checks\n'
open(os.path.join(app, 'heroes.packages', key + '.compilers'), 'w').write(lines + 'sha256-' + hashlib.sha256(('compilers\n' + key + '\n' + lines).encode()).hexdigest() + '\n')
open(os.path.join(app, 'heroes.toml'), 'w').write(f'[dependencies.{NAME}]\nversion = "{VERSION}"\nsum = "{sum_}"\n')
shutil.copyfile(os.path.join(program, 'main.hero'), os.path.join(app, 'main.hero'))
print(len(seen), 'modules', key)
