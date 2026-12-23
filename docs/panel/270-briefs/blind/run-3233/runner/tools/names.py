# The names no file a session reads may hold, and none may reach it: names.txt's, and the person's own, read from git
# and from the home folder as this runs so that none is written in a file of the tree.
import os, subprocess
def names(runner):
    out = [l.rstrip('\n') for l in open(os.path.join(runner, 'names.txt')) if l.strip()]
    for k in ('user.name', 'user.email'):
        said = subprocess.run(['git', '-C', runner, 'config', k], capture_output=True, text=True).stdout.strip()
        out += [said] + said.split() if said else []
    out.append(os.path.basename(os.path.expanduser('~')))
    return sorted(set(out))
