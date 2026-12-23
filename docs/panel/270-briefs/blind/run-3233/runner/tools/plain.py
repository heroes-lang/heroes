# Copies its input to its output with every path of this machine taken out: the area `<area>`, the main checkout
# `<trunk>`, the home folder `~`, the system's temporary folders `<tmp>`, in the plain spelling and in the one the
# CLI names its folders by. run.log and the copies under 270-reports/blind-runs/ pass through it (`plain` below).
# usage (from runner/): ... | python3 -I tools/plain.py
import os, re, subprocess, sys
def table():
    area = subprocess.run([sys.executable, '-I', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'area.py')], capture_output=True, text=True, check=True).stdout.strip()
    trunk = area.split('/.claude/worktrees/')[0]
    home = os.path.expanduser('~')
    pairs = [(area, '<area>'), (trunk, '<trunk>'), (home, '~')]
    pairs += [(re.sub(r'[^A-Za-z0-9]', '-', a), b) for a, b in pairs]
    return pairs
def plain(text):
    for a, b in table():
        text = text.replace(a, b)
    text = re.sub(r'(/private)?/var/folders/[A-Za-z0-9_+]+/[A-Za-z0-9_+]+', '<tmp>', text)
    return re.sub(r'/private/tmp/claude-[0-9]+', '<cli tmp>', text)
if __name__ == '__main__':
    sys.stdout.write(plain(sys.stdin.read()))
