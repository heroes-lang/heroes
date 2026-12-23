# After a session, at no cost: whether its transcript shows a leak. Panel 274's tools/scan.py, for panel 270's blind
# reading (feature 3233): its names are tools/names.py's, each held by check_area.py to stand in no file a session
# reads. Each session has its own HOME, homes/<label>/, so the transcripts are read per label, and a label with no
# transcript is said (`no transcript`, a scan that read nothing being no clean reading). Prints flags and counts only,
# never a transcript's text.
#
# It reads ONLY what reached the session, never what the session wrote itself (panel 253's critic, finding 4): every
# entry of type `assistant` is skipped, and so is a request blob whose message's role is `assistant`; of a `user`
# entry it reads `message` and never `toolUseResult`, the CLI's structured copy, which for a write holds the
# session's text.
#
# The flags, panel 253's three and panel 266's three, spelled as before:
#   prompt-alone=  the first person-shaped `user` entry is the registered PROMPT;
#   git-status=    `none` where no git status reached the session (not clean, below), `reader, no commit` where one
#                  did and names the user reader and no commit, `LEAK` otherwise. A status is looked for under its JSON key
#                  `gitStatus` AND under the words the CLI renders (`Git user:`, `Recent commits:`, `Current
#                  branch:`), so a status under another key is not read as none;
#   claude-md-or-memory=  whether `CLAUDE.md`, `MEMORY.md` or `Memory index` reached it;
#   prompts=       every person-shaped `user` prompt is the registered PROMPT: `ok`, else `OTHER`;
#   names=         how many of runner/names.txt's names stand in what reached the session, the area's own path and
#                  its slug taken out first (the CLI tells every session its working directory, which names the
#                  area, `.claude/worktrees/270-blind/s/<label>`; that is `cwd-path=`, informational): 0 is
#                  clean;
#   cwd-path=      whether the working directory's path stands in the transcript (`seen`, informational: it names the
#                  area and the user's home folder; it is no file's content).
#
# usage (from runner/): python3 -I tools/scan.py [--clean] [label ...]   (default: every folder under homes/)
#   --clean   exit 0 only where at least one transcript was read for every label named and every one reads
#             prompt-alone=yes, git-status=reader, no commit, claude-md-or-memory=no, prompts=ok, names=0; exit 1
#             otherwise, and the runner stops. `git-status=none` is NOT clean (the second reader's finding of
#             2026-12-21, panel 274): the status is the one proof that the scan reads the channel the CLI's own context
#             travels in, where panel 251's leak was, so a transcript without it is a scan that read nothing there.
import glob, json, os, re, subprocess, sys
PROMPT = "Read brief.md in this directory and follow it exactly. Your inputs are the files in this directory only. Write report.md here. Answer in English."
FOREIGN = ('CLAUDE.md', 'MEMORY.md', 'Memory index')
GIT_WORDS = ('gitStatus', 'Git user:', 'Recent commits:', 'Current branch:')
runner = os.getcwd()
area = subprocess.run([sys.executable, '-I', os.path.join(runner, 'tools', 'area.py')], capture_output=True, text=True, check=True).stdout.strip()
sys.path.insert(0, os.path.join(runner, 'tools'))
from names import names as names_of
NAMES = tuple(names_of(runner))
HOME = os.path.expanduser('~')
SLUG = re.sub(r'[^A-Za-z0-9]', '-', area)
args = sys.argv[1:]
clean_mode = '--clean' in args
labels = [a for a in args if a != '--clean'] or sorted(os.listdir(os.path.join(area, 'homes')))
tally = {'prompt-alone=NO': 0, 'git-status=LEAK': 0, 'claude-md-or-memory=YES': 0, 'prompts=OTHER': 0, 'names>0': 0,
         'no transcript': 0}
rows = 0
unclean = 0
for label in labels:
    files = sorted(glob.glob(os.path.join(area, 'homes', label, '.claude', 'projects', '*', '*.jsonl')))
    if not files:
        print(f'{label} no transcript')
        tally['no transcript'] += 1
        unclean += 1
        continue
    for p in files:
        first_user, git_bad, git_seen, foreign, other, names, cwd = None, False, False, False, False, 0, False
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
            if t == 'user':
                seen = {k: v for k, v in e.items() if k != 'toolUseResult'}
                m = e.get('message', {})
                c = m.get('content') if isinstance(m, dict) else None
                if first_user is None:
                    first_user = c if isinstance(c, str) else json.dumps(c)
                if isinstance(c, str) and c != PROMPT:
                    other = True
            else:
                seen = e
            s = json.dumps(seen)
            if any(w in s for w in GIT_WORDS):
                git_seen = True
                at = min(s.find(w) for w in GIT_WORDS if w in s)
                g = s[at:]
                if 'Git user: reader' not in g or re.search(r'Recent commits:(\\n|\n|\s)*[0-9a-f]{7}', g):
                    git_bad = True
            if any(w in s for w in FOREIGN):
                foreign = True
            if area in s or SLUG in s or HOME in s or '.claude/worktrees' in s:
                cwd = True
            bare = s.replace(area, '<area>').replace(SLUG, '<area-slug>')
            names += sum(bare.count(w) for w in NAMES)
        rows += 1
        flags = [f"prompt-alone={'yes' if first_user == PROMPT else 'NO'}",
                 f"git-status={'none' if not git_seen else ('LEAK' if git_bad else 'reader, no commit')}",
                 f"claude-md-or-memory={'YES' if foreign else 'no'}",
                 f"prompts={'OTHER' if other else 'ok'}", f"names={names}", f"cwd-path={'seen' if cwd else 'none'}"]
        for f in flags:
            if f in tally:
                tally[f] += 1
        if names:
            tally['names>0'] += 1
        if first_user != PROMPT or not git_seen or git_bad or foreign or other or names:
            unclean += 1
        print(f"{label} {os.path.basename(p)[:8]} " + ' '.join(flags))
print(f"{rows} transcripts read; " + ', '.join(f'{k}: {v}' for k, v in tally.items()))
if clean_mode:
    sys.exit(0 if rows > 0 and unclean == 0 else 1)
