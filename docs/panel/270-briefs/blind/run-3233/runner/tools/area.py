# Prints where the area of panel 270's blind reading stands, or with `trunk` the main checkout's folder, worked out from
# where git keeps this repository, so that no file here writes a path of the machine it ran on.
# usage (from runner/): python3 -I tools/area.py [trunk]
import os, subprocess, sys
common = subprocess.run(['git', 'rev-parse', '--path-format=absolute', '--git-common-dir'], capture_output=True, text=True, check=True).stdout.strip()
trunk = os.path.dirname(common)
print(trunk if sys.argv[1:] == ['trunk'] else os.path.join(trunk, '.claude', 'worktrees', '270-blind'))
