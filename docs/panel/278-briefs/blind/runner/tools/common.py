# What the tools of this runner share: where things stand, read from the world so that no tracked file holds a
# personal path, and when a session counts.
import json, os, subprocess
runner = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
briefs = os.path.dirname(os.path.dirname(runner))            # docs/panel/278-briefs
reports = os.path.join(os.path.dirname(briefs), '278-reports')
_common = subprocess.run(['git', '-C', runner, 'rev-parse', '--path-format=absolute', '--git-common-dir'],
                         capture_output=True, text=True, check=True).stdout.strip()
root = os.path.dirname(_common)                              # the main checkout, whose .claude/worktrees/ holds the area
area = os.path.join(root, open(os.path.join(runner, 'area.txt')).read().strip())
PROMPT = open(os.path.join(runner, 'prompt.txt')).read().strip()
CAP = 0.80

def lines(name, where=runner):
    return [l.rstrip('\n') for l in open(os.path.join(where, name)) if l.strip()]

def owner_names():
    """The words that name the person whose Mac this is, read from git's own configuration and never written here."""
    out = []
    for k in ('user.name', 'user.email'):
        said = subprocess.run(['git', '-C', root, 'config', k], capture_output=True, text=True).stdout.strip()
        out += [w for w in said.replace('@', ' ').replace('.', ' ').split() if len(w) > 3]
    return sorted(set(out))

def said(label):
    """The run.json of a session: its dictionary, {} where it cannot be read, None where no session ran."""
    p = os.path.join(area, 'out', label, 'run.json')
    if not os.path.exists(p):
        return None
    try:
        return json.load(open(p))
    except Exception:
        return {}

def counts(d):
    return bool(d) and d.get('subtype') == 'success' and d.get('is_error') is False and d.get('terminal_reason') == 'completed'
