# Panel 271's copy (M-homed-issues, 2026-12-11) of panel 270's, itself panel 266's; NAMES changed for this sitting,
# nothing else.
# After a session, at no cost: whether its transcript shows a leak. Panel 253's tools/scan.py (its three flags and
# their spelling unchanged, so the runner's preflight check reads the same line), changed for this area: each session
# has its own HOME, homes/<label>/, so the transcripts are read per label, and a label with no transcript is said
# (`no transcript`, a scan that read nothing being no clean reading). Prints flags and counts only, never a
# transcript's text.
#
# It reads ONLY what reached the session, never what the session wrote itself (panel 253's critic, finding 4): every
# entry of type `assistant` is skipped, and so is a request blob whose message's role is `assistant`; of a `user` entry
# it reads `message` and never `toolUseResult`, the CLI's structured copy, which for a write holds the session's text.
#
# Added for this run, beside the three registered flags:
#   prompts=   every prompt a person-shaped `user` entry carried (a string content) is the registered PROMPT or, for a
#              reader of panel 267 given a second try, the exact text of out/<label>/prompt2.txt: `ok`, else `OTHER`;
#   names=     how many of the project's own names (NAMES) stand in what reached the session: 0 is clean;
#   cwd-path=  whether the working directory's path, which the CLI tells every session, stands in the transcript
#              (`seen`, informational: it names the area and the user's home folder; it is no file's content).
#
# usage (from runner/): python3 -I tools/scan.py [label ...]   (default: every folder under homes/)
import glob, json, os, re, sys
PROMPT = "Read brief.md in this directory and follow it exactly. Your inputs are the files in this directory only. Write report.md here. Answer in English."
FOREIGN = ('CLAUDE.md', 'MEMORY.md', 'Memory index')
NAMES = ('Giuseppe', 'Arici', 'codermine', 'M-homed', 'design.md', 'ROADMAP', 'spec-warden', 'llm-ergonomist',
         'panel 271', 'panel 263', 'panel 235', 'panel 234', 'heroes-lang/heroes', '.claude/rules', 'case-law',
         'task 2298', 'feature 2298', 'task 2358', 'feature 2358', 'task 3006', 'cbstack', 'value_fetched',
         'moved_walk', 'constant_dump', 'hero_caller', 'blind263')
area = os.path.dirname(os.getcwd())
labels = sys.argv[1:] or sorted(os.listdir(os.path.join(area, 'homes')))
tally = {'prompt-alone=NO': 0, 'git-status=LEAK': 0, 'claude-md-or-memory=YES': 0, 'prompts=OTHER': 0, 'names>0': 0,
         'no transcript': 0}
rows = 0
for label in labels:
    files = sorted(glob.glob(os.path.join(area, 'homes', label, '.claude', 'projects', '*', '*.jsonl')))
    if not files:
        print(f'{label} no transcript')
        tally['no transcript'] += 1
        continue
    p2f = os.path.join(area, 'out', label, 'prompt2.txt')
    allowed = {PROMPT} | ({open(p2f).read()} if os.path.isfile(p2f) else set())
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
                if isinstance(c, str) and c not in allowed:
                    other = True
            else:
                seen = e
            s = json.dumps(seen)
            if 'gitStatus' in s:
                git_seen = True
                g = s[s.find('gitStatus'):]
                if 'Git user: reader' not in g or re.search(r'Recent commits:\\n[0-9a-f]{7}', g):
                    git_bad = True
            if any(w in s for w in FOREIGN):
                foreign = True
            names += sum(s.count(w) for w in NAMES)
            if '/Users/joseph' in s or '.claude/worktrees' in s:
                cwd = True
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
        print(f"{label} {os.path.basename(p)[:8]} " + ' '.join(flags))
print(f"{rows} transcripts read; " + ', '.join(f'{k}: {v}' for k, v in tally.items()))
