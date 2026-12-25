# Prints `none` (no session of this label has run), `counts` or `not` (subtype success, is_error false and
# terminal_reason completed, all three, or not), then how many runs of it were put aside as failed.
# usage: python3 -I tools/state.py <label>
import glob, os, sys
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common
label = sys.argv[1]
d = common.said(label)
failed = [p for p in glob.glob(os.path.join(common.area, 'out', label + '.try*')) if not os.path.exists(os.path.join(p, 'void.txt'))]
print('none' if d is None else ('counts' if common.counts(d) else 'not'), len(failed))
