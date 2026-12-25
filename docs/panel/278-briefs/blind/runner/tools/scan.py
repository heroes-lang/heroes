# After a session, at no cost: whether its transcript shows a leak. Panel 253's tools/scan.py
# (docs/panel/253-reports/evidence.tar.xz), with the repairs of panel 274's port of it and the tool list task 3350 asks.
# Prints flags and counts only, never a transcript's text.
#
# It reads ONLY what reached the session, never what the session wrote itself: every entry of type `assistant` is
# skipped, and so is a request blob whose message's role is `assistant`; of a `user` entry it reads `message` and
# never `toolUseResult`.
#
#   prompt-alone=          the first `user` entry is prompt.txt's words and nothing else (no standard input)
#   prompts=               every person-shaped `user` entry is: `ok`, else `OTHER`
#   git-status=            `reader, no commit` where a status reached the session and names the user reader and no
#                          commit, `LEAK` where it names another, `none` where none was seen, which is NOT clean: the
#                          status is the proof that the scan reads the channel the CLI's own context travels in
#   claude-md-or-memory=   whether `CLAUDE.md`, `MEMORY.md` or `Memory index` reached it
#   tools=                 the tools sent, from every `api-request-shape` entry: `Read` alone is clean
#   names=                 how many words of names.txt, and of the owner's name in git's configuration, reached it,
#                          the area's own path taken out first (the CLI tells a session its working directory)
#   paths=                 how many other paths under the home folder reached it, the area's taken out first
#
# usage: python3 -I tools/scan.py [--clean] [label ...]   (default: every folder under homes/)
#   --clean   exit 0 only where a transcript was read for every label named and every one is clean on every flag
import glob, json, os, re, sys
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common
FOREIGN = ('CLAUDE.md', 'MEMORY.md', 'Memory index')
GIT_WORDS = ('gitStatus', 'Git user:', 'Recent commits:', 'Current branch:')
NAMES = common.lines('names.txt') + common.owner_names()
SLUG = re.sub(r'[^A-Za-z0-9]', '-', common.area)
HOME = os.path.expanduser('~')
args = sys.argv[1:]
labels = [a for a in args if a != '--clean'] or sorted(os.listdir(os.path.join(common.area, 'homes')))
read = unclean = 0
for label in labels:
    files = sorted(glob.glob(os.path.join(common.area, 'homes', label, '.claude', 'projects', '*', '*.jsonl')))
    if not files:
        print(f'{label} no transcript')
        unclean += 1
    for p in files:
        first, other, git_seen, git_bad, foreign, names, paths, tools = None, False, False, False, False, 0, 0, set()
        for line in open(p, errors='replace'):
            try:
                e = json.loads(line)
            except Exception:
                continue
            t = e.get('type')
            if t == 'assistant':
                continue
            if t == 'api-request-blob' and isinstance(e.get('message'), dict) and e['message'].get('role') == 'assistant':
                continue
            if t == 'api-request-shape':
                tools |= {str(x.get('name')) for x in (e.get('shape') or {}).get('tools') or []}
            if t == 'user':
                m = e.get('message', {})
                c = m.get('content') if isinstance(m, dict) else None
                if first is None:
                    first = c if isinstance(c, str) else json.dumps(c)
                if isinstance(c, str) and c != common.PROMPT:
                    other = True
                e = {k: v for k, v in e.items() if k != 'toolUseResult'}
            s = json.dumps(e)
            if any(w in s for w in GIT_WORDS):
                git_seen = True
                g = s[min(s.find(w) for w in GIT_WORDS if w in s):]
                if 'Git user: reader' not in g or re.search(r'Recent commits:(\\n|\n|\s)*[0-9a-f]{7}', g):
                    git_bad = True
            foreign = foreign or any(w in s for w in FOREIGN)
            bare = s.replace(common.area, '<area>').replace(SLUG, '<area>')
            names += sum(bare.count(w) for w in NAMES)
            paths += bare.count(HOME)
        read += 1
        clean = (first == common.PROMPT and not other and git_seen and not git_bad and not foreign
                 and tools == {'Read'} and names == 0 and paths == 0)
        unclean += not clean
        print(f"{label} {os.path.basename(p)[:8]} prompt-alone={'yes' if first == common.PROMPT else 'NO'} "
              f"prompts={'OTHER' if other else 'ok'} "
              f"git-status={'none' if not git_seen else ('LEAK' if git_bad else 'reader, no commit')} "
              f"claude-md-or-memory={'YES' if foreign else 'no'} tools={','.join(sorted(tools)) or 'none'} "
              f"names={names} paths={paths} {'clean' if clean else 'NOT CLEAN'}")
print(f'{read} transcripts read, {unclean} not clean')
if '--clean' in args:
    sys.exit(0 if read and not unclean else 1)
