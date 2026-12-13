# Task 3004's counter (panel 263's R18, lane wincost's definition, rebuilt
# 2026-12-11 on the critic's tracked count.py): for each pair of markers,
# the instructions the thread executes from the one after `w_mark_a`
# returns to the call that enters `w_mark_b`, that call not counted.
# Used as: lldb --batch -o "command script import mcount.py" -o "mcount" <binary>;
# `mcount by` also tallies the third pair's instructions by function.
import lldb, collections

def mcount(debugger, command, result, internal_dict):
    target = debugger.GetSelectedTarget()
    tally = command.strip() == "by"
    a = target.BreakpointCreateByName("w_mark_a")
    b_addrs = set()
    err = lldb.SBError()
    process = target.Launch(debugger.GetListener(), None, None, None, None, None, None, 0, False, err)
    if not err.Success():
        print("launch failed: %s" % err); return
    for sym in target.FindFunctions("w_mark_b"):
        b_addrs.add(sym.GetSymbol().GetStartAddress().GetLoadAddress(target))
    if not b_addrs or lldb.LLDB_INVALID_ADDRESS in b_addrs:
        print("no load address for w_mark_b: %s" % b_addrs); process.Kill(); return
    pairs = []
    by = collections.Counter()
    while process.GetState() == lldb.eStateStopped:
        thread = None
        for t in process:
            if t.GetStopReason() == lldb.eStopReasonBreakpoint:
                thread = t; break
        if thread is None:
            process.Continue(); continue
        process.SetSelectedThread(thread)
        ret = thread.GetFrameAtIndex(1).GetPC()
        guard = 0
        while thread.GetFrameAtIndex(0).GetPC() != ret:
            thread.StepInstruction(False)
            guard += 1
            if guard > 1000:
                print("w_mark_a did not return"); process.Kill(); return
        n = 0
        last = tally and len(pairs) == 2
        while thread.GetFrameAtIndex(0).GetPC() not in b_addrs:
            if last:
                by[thread.GetFrameAtIndex(0).GetFunctionName() or "?"] += 1
            thread.StepInstruction(False)
            n += 1
            if n > 5000000:
                print("no w_mark_b after %d" % n); process.Kill(); return
        pairs.append(n - 1)
        process.Continue()
    for i, n in enumerate(pairs):
        print("pair %d %d" % (i, n))
    if len(pairs) >= 3:
        print("per callback %.2f" % ((pairs[2] - pairs[1]) / 100.0))
        for k, v in by.most_common(30):
            print("  %8d %s" % (v, k))
    if len(pairs) == 2:
        print("calibration %d %d" % (pairs[0], pairs[1]))

def __lldb_init_module(debugger, internal_dict):
    debugger.HandleCommand("command script add -f mcount.mcount mcount")
