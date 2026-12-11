# Panel 271, llm-ergonomist (the blind seat): the readers' answers
Assembled by the coordinator on 2026-12-11 from the blind area `.claude/worktrees/271-blind/` (`out/<label>/run.json`, each session's `result`), as `.claude/skills/panel/SKILL.md` § 2 asks: the coordinator copies the report into the sitting's reports directory with a header saying how it was run.
**How it was run**: the runner `runner/run.sh` (panel 270's, itself 266's and 253's), one session at a time, each in its own empty git repository, `HOME` and `TMPDIR` inside the area, `< /dev/null`, `--restricted --safe-mode --strict-mcp-config`, tools `Read,Write`, model `claude-opus-5-5`; the free preflight first (cost 0, scan clean); the spec-warden's registered predictions copied and hashed by the runner before the first paid session. 28 sessions, 5.728263 USD in all by `tools/spent.py`; the scan of all 29 transcripts clean (prompt alone, git status naming `reader` and no commit, no `CLAUDE.md` or memory, no names). Session r25's first run was terminated at about 02:01 with its runner when the coordinator's session ended; its empty `run.json` and its home were set aside (`out/r25-terminated-0201/`, `out/notes.txt`) and r25 ran again; its first run's cost is unread. The sessions had no working `Write` in that environment, so each answered in its final result, which is what stands below; the brief allowed it. The key (label to arm) is at the end, as `runner/key.txt` holds it.

## r01 (arm 2-A), cost 0.2101 USD, completed

I couldn't write `report.md` because I have no Write tool here, so the whole report follows.

# report.md

## answer

**c1** (`park.h`: 4 MiB C stacks, n = 300)
- **verdict:** RUNS. It prints one line: `held 300`
- **confidence:** 3
- **sections:** 13 (the paragraph on callbacks: frames C leaves without their returning, the 1 GiB count, and coroutine switches on a thread with no signal handler), 9 (the last bullet: stacks), 11 (`print`)

**c2** (`park.h`: 4 MiB C stacks, n = 200)
- **verdict:** RUNS. It prints one line: `held 200`
- **confidence:** 3
- **sections:** 13 (same paragraph), 9 (last bullet), 11 (`print`)

**c3** (`park64.h`: 64 KiB C stacks, n = 1000)
- **verdict:** RUNS. It prints one line: `held 1000`
- **confidence:** 3
- **sections:** 13 (same paragraph), 9 (last bullet), 11 (`print`)

## verdict

**object**

## choice_points

1. **Do C's own coroutine stacks count against the 1 GiB?**
   - Section 13 says a callback that never returns keeps four kinds of thing held, and counts them against 1 GiB: values over 4,096 bytes, values holding a `partial` record, buffers lent to C, and "a stack this runtime gave them".
   - The stacks here come from C's `malloc` in the header, not from the runtime. So I did not count them.
   - **Other choice:** count them. c1 then holds 300 × 4 MiB = 1.2 GiB and ABORTS near callback 256, after printing nothing, saying how many callbacks have not returned. c2 (800 MiB) and c3 (64 MiB) still RUN.
   - The text decided this one.

2. **Does the runtime give each callback a stack of its own, and how big?**
   - Section 13 names "a stack this runtime gave them". Section 9 says C that a callback calls runs on "the stack C called the callback on". Together they hint that the runtime may run callbacks on stacks it allocates. Neither section says when it does, or how big such a stack is.
   - I chose: no runtime stack here, or one small enough not to matter. All three then RUN.
   - **Other choice:** each callback gets a runtime stack of S bytes, and every unreturned one stays held. c3 ABORTS once S is more than about 1 MiB (1000 callbacks); c1 once S is more than about 3.4 MiB; c2 once S is more than about 5 MiB. Each would abort partway through the callbacks, print nothing, and say how many callbacks have not returned.
   - I decided this one, not the text. It is why my confidence is 3 and not 5.

3. **Does the switch itself abort?**
   - Section 13 says that on a thread where no signal handler of C's has run, no coroutine switch or jump of C's makes a callback, or a return into the program, abort in those words.
   - So `swapcontext` out of `held_yield`, and `held_run` returning, do not abort. The text decided this.

4. **Do unreturned callbacks abort when `main` returns?**
   - Only leases nobody ends, handles nobody consumes, and threads nobody waits for are said to abort when `main` returns. Callbacks are not on that list, so I chose no abort.
   - **Other choice:** an abort after `held N` is printed.

5. **Is 64 KiB enough stack for `pause`?**
   - I took it to be enough, since `pause` holds no large values. The spec gives no stack size per frame.
   - **Other choice:** c3 runs out of stack. Section 9 calls that C's, so it would crash rather than give a runtime abort.

## argument

The obvious trap is c1: 300 × 4 MiB is more than 1 GiB. But section 13 counts only what the program's own frames hold: values over 4 KiB, `partial` records, buffers lent to C, and stacks the runtime gave. C's `malloc`'d coroutine stacks are none of those, and `pause` holds nothing large. Section 13 also says a coroutine switch on a thread with no signal handler never aborts. So all three should print `held N`. The weak point is the phrase "a stack this runtime gave them". It suggests the runtime may put callbacks on stacks of its own, but never says when or how big. If such stacks exist and are large, c3 aborts first (1000 callbacks), then c1. That gap leaves the reader guessing, so I object.

## prediction

About 55% of models given these files will answer RUNS for all three. Roughly 25% will make c1 ABORTS by counting C's stacks. Roughly 20% will answer NOT PROMISED for some or all of them, citing the runtime-stack gap.

## condition

- **Approve** if the spec said explicitly that a callback runs on the stack C called it on, and that the runtime gives it no stack of its own except in named cases.
- **Veto** if running the programs shows that the runtime does give callbacks stacks big enough to make c3 or c1 abort. The text, as I read it, would then have misled me.

## context

Only `brief.md`, `task.md`, `spec.md`, `c1.hero`, `c2.hero`, `c3.hero`, `park.h` and `park64.h` from this directory reached my context, along with the system's tool and environment instructions. No other project rule, memory or document did.

## r02 (arm 1-A), cost 0.2424 USD, completed

I can't write `report.md`: the only tool I have is Read. As the brief allows, here is the whole report instead.

# report.md

## answer

**u1**
- **build**: `REFUSED`, at `u1.hero` line 6. The refusal says that `a` is a `Slot` handle whose life has ended on every path, through `slot.close(@a)`, so reading it in `slot.value(s: a)` is a compile error.
- **run**: none, because it does not build. If the compiler only checks for ended handles inside each function, it builds instead. It then `ABORTS` at the call `slot_value(s: s)` (`slots/slot.hero` line 11, reached from `u1.hero` line 6), because that hands C a handle whose life has ended. It prints nothing before the abort.
- **confidence**: 3
- **sections**: 13 (handles; `consumes`; "Giving one back ends it: reading it where every path has ended it is a compile error; elsewhere … aborts"; "mark the parameter `@` and the value does not survive the call"), 5 (an `@` parameter that something "writes or ends"), 9 (`@` parameters).

**u2**
- **build**: `BUILDS`. `close_if` ends `s` on one path only, so `a` has not ended on every path when it is read.
- **run**: `RUNS`, and prints:
  ```
  7
  ```
  `really` is `false`, so `a` is still live when `slot_value` reads it, and `slot.close(@a)` then ends it. No handle is left unconsumed when `main` returns, so nothing aborts.
- **confidence**: 4
- **sections**: 13, 5, 8 (paths), 11 (`print`), 9.

**u3**
- **build**: `REFUSED`, at `u3.hero` line 6. The refusal is the same as u1's: `a` has ended on every path, because `shut` → `close` → `slot_close` consumes it, so reading it is a compile error.
- **run**: none, because it does not build. Under the other reading it `ABORTS` at `slot_value(s: s)`, `slots/slot.hero` line 11, from `u3.hero` line 6, and prints nothing before.
- **confidence**: 3
- **sections**: 13, 5, 9.

## verdict

**object**

## choice_points

1. **Does "every path has ended it" follow the handle into the functions it is passed to with `@`?** I chose yes. The spec says a function's `@` parameter can be "ended", and that marking the parameter `@` means "the value does not survive the call". Under that reading, u1 and u3 are refused at line 6. The other reading (each function checked on its own, so `close(@a)` is opaque to `main`) has u1 and u3 build and then abort at `slot_value` in `slots/slot.hero` line 11, printing nothing.
2. **Does an end two calls deep (`shut` → `close`) count the same as one call deep?** I chose yes, because a summary of what each function ends would naturally pass through. If only direct calls counted, u3 would build and abort at runtime while u1 was refused.
3. **Is `close_if`, which ends `s` on only one path, accepted?** I chose yes: something ends it, and the leftover uncertainty is handled at runtime. If an `@` handle parameter had to be ended on all paths or on none, u2 would be refused at `slots/slot.hero` line 16 or 18.
4. **Do the names `close` and `slot.close(...)` clash with the mailbox `close` that is "written only after a dot"?** I chose no. A call qualified by a module name is not a method call, and the clash rule covers only a function that takes a mailbox or thread first. If it did clash, all three programs would be refused at their `slot.close` / `slot.shut` lines or in `slot.hero`.
5. **Does `extern "slot.h"`, with no `link`, need a library?** I chose no: the header's functions are `static inline`. Otherwise every program would fail to link.
6. **Is the header found next to the package's module?** I assumed it is, since the spec doesn't say. Otherwise all three would be refused at `slots/slot.hero` line 1.

## argument

The spec states the two outcomes that matter. Reading a handle where every path has ended it is refused at compile time; reading it elsewhere aborts at runtime. What it never says is whether "path" goes into functions the handle is passed to with `@`. The hints ("an `@` parameter nothing writes or ends", "the value does not survive the call") point to the compiler summarising each function. That is how I read it, but I inferred it. The text doesn't decide it. So for u1 and u3 the spec leaves a coin toss between a compile error and a runtime abort, and so does a model reading it. Only u2 is decided by the text: it runs and prints 7. That is a gap the reader has to guess across, not a misleading statement, so I object rather than veto.

## prediction

About 35% of models given these same files will give exactly this answer set (u1 REFUSED at line 6, u2 RUNS and prints 7, u3 REFUSED at line 6). Above 75% will get u2 right. Most of the rest will answer ABORTS for u1 and/or u3, or will split u1 and u3 from each other.

## condition

I would change to **approve** if models given these files agreed on u1 and u3 at a rate of 80% or more and matched what the real compiler does. I would change to **veto** if the real compiler did the opposite of the reading the text favours (u1 and u3 build and abort at runtime) and most models still answered REFUSED, because then the hints would be misleading.

## context

Nothing outside this directory's files reached my context, apart from the system and tool setup of this session: it said I am a Claude agent, gave the working directory and date, and listed the Read tool. I read only `brief.md`, `task.md`, `spec.md`, `heroes.toml`, `u1.hero`, `u2.hero`, `u3.hero`, `slots/slot.hero` and `slots/slot.h`.

## r03 (arm 1-B), cost 0.2009 USD, completed

I only had a Read tool, so I couldn't write `report.md`. As the brief allows, the whole report is below.

# report.md

## answer

**u1**
- **build**: `REFUSED`, at `u1.hero` line 6 (`print(slot.value(s: a))`). The compiler refuses to read `a` because `slot.close(@a)` ends its `@` parameter on every path, so the handle's life has ended wherever line 6 is reached.
- **run**: none, because it does not build.
- **confidence**: 5
- **sections**: 13 (a call of a program function that ends its `@` parameter on every path ends the handle; reading it where every path has ended it is a compile error; `consumes`, `acquires`), 9 (`@` parameters), 5, 1 (`use <pkg>/module`, `path` entry)

**u2**
- **build**: `BUILDS`
- **run**: `RUNS`. It prints:
  ```
  7
  ```
  `close_if(@a, really: false)` ends the handle on only one path, so reading `a` is not refused when compiling. With `really` false at run time, `slot_close` is never called and the handle is still live. `slot_value` returns 7. `slot.close(@a)` then ends the handle, so none is left unconsumed when `main` returns.
- **confidence**: 4
- **sections**: 13 (a handle is ended only on every path; otherwise handing an ended handle to C aborts at run time; an unconsumed handle aborts when `main` returns), 8 (paths), 9, 11 (`print`), 5

**u3**
- **build**: `REFUSED`, at `u3.hero` line 6 (`print(slot.value(s: a))`). The compiler refuses to read `a` because `slot.shut(@a)` ends its `@` parameter on every path through its call of `close(@s)`.
- **run**: none, because it does not build.
- **confidence**: 5
- **sections**: 13 ("itself or by such a call", so ending the handle carries through `shut` → `close` → `slot_close ... consumes`), 9, 5

## verdict

approve

## choice_points

1. **Does a `path` entry for a single package need a `packages` list?** (§1, "An entry publishing several packages under one version, or its `path`, places only those its `packages` names")
   - My choice: no. The entry's name `slots` is the package, so `use <slots>/slot` resolves.
   - The other reading: every `path` entry must name its packages. All three programs would then be refused at line 1 (`use <slots>/slot`).
2. **Is `close_if`'s `@s` an "`@` parameter nothing writes or ends" (§5)?**
   - My choice: no. One path ends it, so it is ended by something.
   - The other reading: compiling `slot.hero` line 16 fails, so all three programs are refused there.
3. **Does a call that ends the handle on only some paths make a later read a compile error?**
   - My choice: no. §13 says "on every path", so the check moves to run time. u2 builds and prints `7`.
   - The other reading: u2 is refused at line 6.
4. **Does the "every path" check carry through nested calls (u3)?**
   - The spec decided this: "itself or by such a call". The other reading would build u3 and then abort when `slot_value` is called at line 6, printing nothing.
5. **u1: refused when compiling, or abort at run time?**
   - The spec decided this: a read "where every path has ended it is a compile error". Run-time aborts are only for the other cases.
6. **Does `slot_value(s: Slot)` without `lent` mean C "keeps" the handle?**
   - My choice: this has no effect on a handle, since nothing gives the life away.
   - The other reading: some transfer of the handle's life, which the spec does not support without `transfers`.
7. **Does the call `close_if(@a, really: false)`, which mixes a positional and a named argument, build?**
   - My choice: yes. The grammar `Arg` allows it, and the two parameters have different types, so names are optional.

## argument

§13 decides u1 and u3 directly. A call to a program function that ends its `@` parameter on every path ends the handle, "itself or by such a call", and reading it where every path has ended it is a compile error. `close` ends it directly. `shut` ends it through `close`. So both programs are refused at the read on line 6. `close_if` ends the handle on only one path, so u2 compiles. With `really: false` it never calls `slot_close`. It prints 7, closes the handle, and leaves no unconsumed handle when `main` returns. The only real ambiguity is how the `packages` sentence in §1 applies to `path` entries, and the most natural reading lets the build go ahead.

## prediction

About 75% of models given these files will answer: u1 REFUSED at line 6, u2 BUILDS and RUNS printing `7`, u3 REFUSED at line 6. The most likely wrong answer is u1/u3 aborting at run time instead of being refused when compiling, in about 15% of models.

## condition

I would change the verdict to object if more than 30% of models do any of these:
- call u1 or u3 a run-time abort;
- refuse u2;
- refuse everything on the `packages` or unused-`@` rules.

I would change it to veto if the real tool builds u3 (meaning the "every path" check does not carry through `shut`) or refuses u2.

## context

Only the files in this directory reached my context: `brief.md`, `task.md`, `spec.md`, `u1.hero`, `u2.hero`, `u3.hero`, `heroes.toml`, `slots/slot.hero` and `slots/slot.h`. Apart from those, the only other instructions were the system prompt for this agent, which covers tool use and the working directory. No other rule, memory, contract or project document reached me.

## r04 (arm 2-A), cost 0.2149 USD, completed

I couldn't write `report.md`: I only have a Read tool here, so the whole report follows instead.

# report.md

## answer

**c1** (`n: 300`, 4 MiB stacks from C)
- **verdict:** NOT PROMISED. There are two possible outcomes:
  - **(a) RUNS**, printing one line: `held 300`.
  - **(b) ABORTS** at about callback ⌈1 GiB / S⌉, where S is the size of the stack the runtime gives each callback. It aborts during `held_run`, so nothing is printed first. The abort says how many callbacks have not returned.
  - (a) happens if the runtime gives a callback no stack of its own, or one smaller than about 3.4 MiB. (b) happens otherwise.
- **confidence:** 3
- **sections:** 13 (the paragraph on callbacks whose frames C leaves, and the paragraph saying a coroutine switch does not cause an abort where no signal handler ran), 9 (last bullet), 6, 11 (`print`)

**c2** (`n: 200`, 4 MiB stacks from C)
- **verdict:** NOT PROMISED. There are two possible outcomes:
  - **(a) RUNS**, printing `held 200`.
  - **(b) ABORTS** at about callback ⌈1 GiB / S⌉, printing nothing first. The abort says how many callbacks have not returned.
  - (b) happens only if the runtime's stack per callback is about 5.1 MiB or more.
- **confidence:** 3 (I lean towards RUNS)
- **sections:** 13, 9, 6, 11

**c3** (`n: 1000`, 64 KiB stacks from C)
- **verdict:** NOT PROMISED. There are two possible outcomes:
  - **(a) RUNS**, printing `held 1000`.
  - **(b) ABORTS** at about callback ⌈1 GiB / S⌉, printing nothing first, with the same message.
  - (b) happens if the runtime's stack per callback is about 1 MiB or more.
- **confidence:** 3
- **sections:** 13, 9, 6, 11

## verdict
**object**

## choice_points
1. **Are C's own `malloc`'d coroutine stacks counted against the 1 GiB limit?** Section 13 counts only "a stack this runtime gave them". I chose not to count C's stacks, because C allocated them.
   - If they were counted, c1 would abort at about callback 257 (256 × 4 MiB = 1 GiB), printing nothing. c2 (800 MiB) and c3 (64 MiB) would run.
2. **Does the runtime give a callback a stack of its own, and how big is it?** Section 9 says "C that a callback calls runs on the stack C called the callback on". That sentence only makes sense if the callback itself may run somewhere else. Section 13 also lists "a stack this runtime gave them" among what is held. No size is given anywhere.
   - I chose to leave the size open, which makes all three NOT PROMISED.
   - Assuming no runtime stack, or a small one (for example 64 KiB), would make all three RUNS.
   - Assuming a stack like a typical 8 MiB thread stack would make all three ABORT, at about callbacks 129, 129 and 129.
3. **Do the other counted items apply?** I chose no. `pause` holds only an `i64`, no `partial` record, and no buffer lent to C. The only thing left that could add to the count is the runtime's stack.
4. **Does the coroutine switch itself cause an abort?** I chose no. Section 13 says that on a thread where no signal handler of C's has run, no coroutine switch makes a callback or a return abort "in these words". So `swapcontext` without a signal does not abort.
   - Reading `swapcontext`/`setcontext` as a cause of the "handler was not seen to end" abort would make all three abort at the first callback.
5. **Do callbacks that never returned cause an abort when `main` returns?** I chose no. The list of things that abort at the end of `main` (leases, handles, threads) does not include unreturned callbacks.

## argument
The specification says which held things count against 1 GiB: big values, `partial` records, buffers lent to C, and "a stack this runtime gave them". It does not count C's own allocations, so 300 × 4 MiB of C's memory does not by itself cause an abort. `pause` holds nothing on the list. That leaves the runtime's stack per callback as the deciding fact. Section 9 suggests such a stack exists, but nothing states its size or whether it is used for callbacks on C's coroutine stacks. The thresholds are about 3.4 MiB (c1), 5.1 MiB (c2) and 1 MiB (c3). These fall right where plausible stack sizes sit, so the outcome cannot be derived from the text. A model will guess, most likely by counting C's stacks (c1 ABORTS, c2 and c3 RUN) or by assuming no runtime stack (all RUN).

## prediction
At most 25% of models given these files will answer NOT PROMISED for all three. About 45% or more will answer c1 ABORTS (around callback 257), c2 RUNS and c3 RUNS, by counting C's stacks. This is falsified if 50% or more answer NOT PROMISED for all three.

## condition
I would move to **approve** if a sentence in the specification, which I missed or which gets added, did either of these:
- stated the size of the stack the runtime gives a callback running on a C stack, or
- said that no such stack is given on a `makecontext` stack,

and models then agreed on a single outcome on their first try. I would move to **veto** if experiments showed most models confidently counting C's `malloc`'d stacks because of the phrase "a stack this runtime gave them".

## context
Nothing outside this directory reached me apart from the agent harness's system instructions: a generic tool and environment description, the working directory and the date. I read only `brief.md`, `task.md`, `spec.md`, `c1.hero`, `c2.hero`, `c3.hero`, `park.h` and `park64.h`.

## r05 (arm 1-C), cost 0.2109 USD, completed

I couldn't write `report.md` because I only have a Read tool and no way to write files. As the brief allows, here is the whole report.

# report.md

## answer

**u1**
- **build:** REFUSED. The refusal is at `u1.hero` line 6, `print(slot.value(s: a))`: it reads `a` after `slot.close(@a)` has ended its life on every path, which is a compile error.
- **run:** none, because it does not build.
- **confidence:** 4
- **sections:** 13 (the `consumes` paragraph, from "Giving one back ends it…" to "reading it where every path has ended it is a compile error"), 9 (`@` parameters), 5 (cells re-bound through an `@` argument), 1 (`use <pkg>/mod` with a `path` entry).

**u2**
- **build:** BUILDS.
- **run:** RUNS, and prints one line:
  ```
  7
  ```
  `close_if` has no `consumes`, so the compiler does not treat `a` as ended. With `really: false` it never calls `slot_close`, so `slot.value` reads 7. Then `slot.close(@a)` ends the handle, so nothing is left unconsumed when `main` returns.
- **confidence:** 4
- **sections:** 13 ("which a function writes exactly where it ends that parameter on every path"; "elsewhere handing it to C again or `==` on it aborts"; `consumes` with `@`), 9, 5, 8.

**u3**
- **build:** REFUSED. The refusal is at `u3.hero` line 6, `print(slot.value(s: a))`: it reads `a` after `slot.shut(@a)` has ended its life on every path, which is a compile error. (`shut` is valid: it ends `s` on every path through `close(@s)`, and it does write `consumes`.)
- **run:** none, because it does not build.
- **confidence:** 4
- **sections:** 13, 9, 5, 1.

## verdict
approve

## choice_points
1. **Who the rule "reading it where every path has ended it is a compile error" applies to.** I read it as applying to the caller's place that was handed to a `consumes` `@` parameter. So `a` counts as ended after `close(@a)` or `shut(@a)`, and u1 and u3 are refused. The other reading limits the rule to the callee's own parameter. Then the caller's read would fall under "elsewhere … handing it to C again … aborts", and u1 and u3 would build and ABORT at the `slot.value` call on line 6, printing nothing. Since `slot_close` does nothing in C, an unchecked run would even print `7`.
2. **Whether ending an `@` parameter on only some paths, without `consumes`, is allowed (`close_if`).** I took it as allowed. The phrase "exactly where it ends … on every path" fixes when `consumes` must be written, and the "elsewhere … aborts" clause assumes handles can be ended conditionally and tracked at run time. The other reading treats partial ending as an error, which would refuse `slots/slot.hero` line 18 (`slot_close(s)` inside `close_if`) in every program that uses the module. All three programs would then be REFUSED there.
3. **Whether calling `slot_close(s)` on an `@` parameter counts as "passing one the function borrowed".** I took it as not borrowed, because the spec says "mark the parameter `@` and the value does not survive the call". The other reading would refuse `slot.hero` lines 14 and 18.
4. **Whether the `slot_value` parameter needs `lent`.** I took it as not needed: the keep-unless-`lent` rule applies to lends, and a handle passed by copy is not a lend. The other reading would refuse `slot.hero` line 5.
5. **Whether the catalogue entry is enough.** I took a single-package `path` entry as enough without a `packages` list. The other reading would refuse the `use` on line 1 of every program.

## argument
Section 13 says plainly that handing a handle to an `@` parameter marked `consumes` ends its life, and that "reading it where every path has ended it is a compile error". u1 and u3 read `a` straight after such a call (`shut` passes the life on through `close`), so both are refused at line 6. `close_if` doesn't write `consumes`, which matches "writes exactly where it ends that parameter on every path". Section 13's "elsewhere … aborts" case shows that ending a handle on some paths only is allowed and checked at run time. u2 takes the `false` branch, prints 7, and then closes the handle properly. The text decided all of this. I decided only that "it" means the caller's handle (choice point 1).

## prediction
About 65% of models given these files will answer REFUSED / BUILDS+RUNS "7" / REFUSED. Most of the rest will answer ABORTS at line 6 for u1 and u3.

## condition
I would change the verdict to object in either of two cases:
- more than 30% of models pick the other reading of choice point 1 (ABORTS at run time) or of choice point 2 (refused in `slot.hero`);
- the real tool refuses `close_if` or lets u1 build.

## context
Only the files in this directory reached my context: `brief.md`, `task.md`, `spec.md`, `u1.hero`, `u2.hero`, `u3.hero`, `heroes.toml`, `slots/slot.hero` and `slots/slot.h`. No other instruction, rule, contract, memory or document did, apart from the general agent system prompt (working directory and date).

## r06 (arm 2-B), cost 0.2035 USD, completed

I can't write `report.md` because I only have the Read tool here, so the whole report is below, as the brief says to do in that case.

# Report

## answer

**c1** (`park.h`: 4 MiB coroutine stacks, n = 300)
- **verdict:** ABORTS. It stops when C makes callback number 257 (k = 256), after about 256 callbacks, while `held_run` is still running. It prints no lines, because the only `print` runs after `held_run` returns. The abort says the program passed its 1 GiB limit and gives how many callbacks have not returned (about 256).
- **confidence:** 4
- **sections:** 13 (callback stacks; frames C leaves are kept and counted against 1 GiB; abort naming callbacks not returned), 9 (stack paragraph; C that a callback calls runs on C's stack), 6 (abort), 11 (`print`)

**c2** (`park.h`: 4 MiB coroutine stacks, n = 200)
- **verdict:** RUNS. It prints one line:
  `held 200`
- **confidence:** 4
- **sections:** 13, 9, 11, 6

**c3** (`park64.h`: 64 KiB coroutine stacks, n = 1000)
- **verdict:** RUNS. It prints one line:
  `held 1000`
- **confidence:** 4
- **sections:** 13 (the 64 KiB floor and the 1 GiB count), 9, 11

### How I worked it out
- **Stack size per callback:** Section 13 gives each callback a runtime stack "as large as the room left on the stack C called it on (… one given to `makecontext`) but never under 64 KiB."
  - In c1 and c2, C calls the callback on a 4 MiB `makecontext` stack. Only `held_entry`'s small frame is in use, so each callback stack is just under 4 MiB.
  - In c3 the room left is just under 64 KiB, so the 64 KiB floor applies.
- **Stacks are never freed:** None of the coroutines is ever resumed. Section 13 says such stacks "stay held until the program ends, counted with the live ones against 1 GiB … past which it aborts, saying how many callbacks have not returned."
- **The totals:**

  | Program | Stacks × size | Total | Result |
  |---|---|---|---|
  | c1 | 300 × ~4 MiB | over 1 GiB | 1 GiB ÷ just under 4 MiB = 256, so the 257th stack goes past |
  | c2 | 200 × ~4 MiB | ~800 MiB | under the limit |
  | c3 | 1000 × 64 KiB | 62.5 MiB | under the limit |

- **Nothing else aborts:**
  - No signal handler of C's ever runs. Section 13 says that on such a thread no coroutine switch makes a callback abort "in these words."
  - All callbacks run on the main thread, which the program started.
  - `held_yield` runs on C's own coroutine stack (section 9), and 64 KiB is enough for `swapcontext`.
  - The memory still held at the end isn't a lease, handle or thread, so nothing aborts when `main` returns.

## verdict

**approve**

## choice_points

1. **Whether the runtime knows the room left on a `makecontext` stack.** The spec names "one given to `makecontext`" as a stack whose room counts, so I took it as known: about 4 MiB per callback in c1 and c2, and 64 KiB in c3. If the room were treated as unknown, each stack would be 8 MiB. Then c1 and c2 would both abort after about 128 callbacks, and c3 would abort after about 128 too, since 8 MiB would replace the 64 KiB floor.
2. **When the abort happens.** I put it at the moment the over-limit callback gets its stack, so the 257th call fails after 256 have run. If the count were checked only when C leaves a callback's frames, it would still be at about the 256th–257th callback. The output is the same either way: nothing printed.
3. **Rounding and guard pages.** I assumed each stack is about the room left, possibly rounded up to a 16 KiB page. That still gives 256 that fit. If guard pages were added to the count, the limit would fall to about 255. The task asks for "about," so this doesn't change the answer.
4. **What counts against the 1 GiB.** I counted only stacks the runtime gave. C's own `malloc`ed coroutine stacks are C's memory, not "a stack this runtime gave them." If they counted too, c1 would abort at about 128 and c2 at about 128 (2 × 4 MiB × 128 = 1 GiB), while c3 would still run.
5. **Exact abort wording.** The spec says only "saying how many callbacks have not returned." I didn't make up the exact text.

## argument

Section 13 settles all three cases. Each callback gets a runtime stack sized to the room left on its `makecontext` stack, with a 64 KiB floor. Callbacks that C never returns to keep their stacks, and those stacks count against 1 GiB, with an abort that gives how many callbacks have not returned. Simple arithmetic then decides: c1 needs 300 × ~4 MiB, which is more than 1 GiB, so it aborts at about 256 before printing. c2 needs about 800 MiB and prints `held 200`. c3 needs 62.5 MiB and prints `held 1000`. The signal-handler clauses say explicitly that they don't apply on a thread with no handler. My only real judgement call was treating the room on a `makecontext` stack as known, and the spec's own parenthetical names that case, so the text decided almost everything.

## prediction

At least 70% of models given these files will answer c1 ABORTS (about 256 callbacks, nothing printed), c2 RUNS `held 200`, and c3 RUNS `held 1000`. The most likely different answer is c2 aborting at about 128, from reading the room on a `makecontext` stack as unknown (8 MiB). I expect that from at most 20%.

## condition

I would change to **object** if more than 30% of models disagree on c2 or c3, especially by applying the 8 MiB "not known" rule to a `makecontext` stack or by counting C's own stacks. I would change to **veto** if the real implementation on arm64 macOS gives a different outcome from what the spec describes. Examples: c2 aborting, c1 running, or c1 aborting at a count far from 256.

## context

Besides the files in this directory (`brief.md`, `task.md`, `spec.md`, `c1.hero`, `c2.hero`, `c3.hero`, `park.h`, `park64.h`), only the harness's own system instructions reached my context. Those cover the tool setup and the working directory, and say nothing about Heroes. No other rules, memory or documents about the language reached me.

## r07 (arm 1-B), cost 0.2136 USD, completed

I only have the Read tool, so I can't create `report.md`. The brief says to give the whole report as the final answer in that case, so here it is.

# Report

## answer

**u1**
- **build**: `REFUSED`, at `u1.hero` line 6 (`print(slot.value(s: a))`). The compiler says `a` is read after `slot.close(@a)` has ended its handle's life on every path.
- **run**: none, because it does not build.
- **confidence**: 5
- **sections**: 13 (a `consumes` call ends a handle's life; so does a program function that ends its `@` parameter on every path; reading the handle where every path has ended it is a compile error), 9 (`@` parameters), 5, 1 (`use <slots>/slot`, the `path` entry in the catalogue).

**u2**
- **build**: `BUILDS`
- **run**: `RUNS`, and prints:
  ```
  7
  ```
  `close_if` ends its `@` parameter on only one path, so the call `slot.close_if(@a, really: false)` does not end `a`'s life. At run time `really` is false, so nothing reaches `slot_close`. `slot.value` reads 7. Then `slot.close(@a)` ends the handle, so no handle is left unconsumed when `main` returns.
- **confidence**: 4
- **sections**: 13, 9 (named arguments; `@` at the call site), 5 (an `@` argument counts as re-binding the cell), 11 (`print`), 6/8 (`close_if` has no `->`, so it owes no `return`).

**u3**
- **build**: `REFUSED`, at `u3.hero` line 6 (`print(slot.value(s: a))`). The compiler says `a` is read after `slot.shut(@a)` has ended its handle's life on every path. `shut` ends its `@` parameter on every path by calling `close`, and `close` ends it by calling `slot_close`, which is marked `consumes`.
- **run**: none, because it does not build.
- **confidence**: 4
- **sections**: 13 ("a call of a function of the program that ends its `@` parameter on every path, itself or by such a call"; "reading it where every path has ended it is a compile error"), 9, 1.

## verdict

**approve**

## choice_points

1. **Does a call that ends the handle through two levels of program functions (u3: `shut` → `close` → `slot_close`) count as ending it?** I read "itself or by such a call" as recursive, so u3 is refused at compile time. The other reading counts only one level. Then u3 would build, and the run would abort when `slot.value` hands the ended handle to C (`slot_value(s: s)`, `slot.hero` line 11), printing nothing first.
2. **Does an `@` parameter that is ended on only some paths (`close_if`) make anything an error?** The spec has no such rule. Its only rule here is "an `@` parameter nothing writes or ends", and `close_if` does end `s` on one path. So I said the package compiles, and in u2 the call does not end `a`. The other reading would refuse `slot.hero` line 16 for every program that uses the package, which would make all three REFUSED.
3. **Mixed positional and named arguments (`slot.close_if(@a, really: false)`).** The two parameters have different types, so names are optional. The grammar (`Arg = [ ident ":" ] ...`) lets each argument be labelled or not, so I took the call as valid. The other reading refuses `u2.hero` line 5.
4. **The wording of the refusals.** The spec says reading the handle is a compile error but gives no message text. I paraphrased what it would say, so the content comes from the spec and the wording is mine.
5. **Is `close` a taken built-in name?** Section 11 lists mailbox `close` as a method, not as a built-in. The only rule is that no function named `close` may take a mailbox or thread first, and this one doesn't. So I took the package's `close` as valid. The other reading would make the package shadow a built-in and refuse all three programs.
6. **The header uses `static inline` functions with no `link`.** I took that to be fine: the header supplies the symbols, and `link` is needed only "when the symbols need one". The header's comment ("a pool of four slots") is irrelevant here, because each program opens only one slot.

## argument

Section 13 decides u1 outright: `close` ends its `@` parameter on every path, and "reading it where every path has ended it is a compile error". u3 depends on "itself or by such a call", which makes ending a handle carry through nested calls, so `shut` ends the handle too and the read is refused. u2 depends partly on rules that don't exist: nothing forbids a handle that is ended on only some paths, so the read compiles. At run time `really` is false, so the handle is still alive, the program prints 7, and the final `close` leaves nothing leaking. The spec decides every build and run outcome. The only gap is the exact wording of the refusal messages.

## prediction

About 70% of models given these files will give REFUSED / RUNS "7" / REFUSED with the right lines. The most common miss will be u3 called a run-time abort, at about 20%, and some will call u2 refused for the partial `close_if`, at about 10%.

## condition

I would change to **object** if more than 30% of models read "itself or by such a call" as one level only and call u3 a run-time abort. I would also change to object if the real compiler refuses `close_if` or the mixed arguments, because then the spec would have hidden a rule.

## context

My context also held the agent-harness system prompt: it said I am a Claude agent built on the Claude Agent SDK, gave the working directory (a path containing `271-blind`) and the date, and listed the tools. No other instruction, rule, contract, memory or document reached me. I read only `brief.md`, `task.md`, `spec.md`, `heroes.toml`, `u1.hero`, `u2.hero`, `u3.hero`, `slots/slot.hero` and `slots/slot.h`.

## r08 (arm 3-A), cost 0.1984 USD, completed

I couldn't save `report.md` because I only had a Read tool, so the full report is below.

# report.md

## answer

- **build**: `REFUSED`. These lines of `kbd.hero` are refused:
  - line 2, `constant KEY_B: i64`: it is read through an enumerator (`KEY_B` in `enum key_code`), and a package named by `version` may not bind such a constant.
  - line 3, `constant KEY_ESCAPE: i64`: it is also read through an enumerator (`KEY_ESCAPE = 256`), which is not allowed in a package named by `version`.
  - line 4, `constant KEY_REPEAT_DELAY: f64`: its value is a float (`#define KEY_REPEAT_DELAY 0.25`), and a group constant in a package named by `version` is never a float.
  - line 11, `constant KEY_HIGHLIGHT: Colour`: its value is a record (`((Colour){255, 200, 0, 255})`), and a group constant in a package named by `version` is never a record.
  - Line 5, `KEY_MAX_HELD`, is a plain integer macro and is accepted. The same file built for the author because a `path` entry is outside the rule.
- **run**: none. The program does not build.
- **change**: `keys.h` stays as it is. The four refused values become written Heroes constants in `kbd.hero`, which becomes:

```
extern "keys.h"
    constant KEY_MAX_HELD: i64
    record Colour
        r: u8
        g: u8
        b: u8
        a: u8

constant KEY_B: i64
    66

constant KEY_ESCAPE: i64
    256

constant KEY_REPEAT_DELAY: f64
    0.25

constant KEY_HIGHLIGHT_G: u8
    200

function b() -> i64
    return KEY_B

function escape() -> i64
    return KEY_ESCAPE

function delay() -> f64
    return KEY_REPEAT_DELAY

function most_held() -> i64
    return KEY_MAX_HELD

function highlight_green() -> u8
    return KEY_HIGHLIGHT_G
```

  After this change it builds and prints `66`, `256`, `0.25`, `6`, `200`, one per line.
- **confidence**: 4 for the refusal and the four lines (the specification says so), 3 for the change.
- **sections**: 13 (the group-`constant` sentence, the header checks, records), 1 (catalogue: `version`/`sum` versus `path`), 4 (constants: SCREAMING_CASE, a body over literals), 2 (literal typing), 3, 11 (`print` of a float and a `u8`).

## verdict

**approve**

## choice_points

1. **What "one read through an enumerator or object" covers.** I read it as covering `KEY_B` (implicit value 66) and `KEY_ESCAPE` (written `= 256`), since both are enumerators. If only implicit enumerators counted, line 3 would build and only lines 2, 4 and 11 would be refused.
2. **Whether `KEY_HIGHLIGHT` is refused as a record or as an "object".** It is a macro expanding to a compound literal, but its type is a record, so it is refused either way. The other reading gives the same answer.
3. **Whether the rule applies to the fetched package.** `heroes.toml` names `kbd` by `version`, so I applied it. Under `path` (the author's setup) it builds and prints the five lines, which matches the task's history.
4. **Which file to change.** I changed `kbd.hero` only. The other option is to add literal integer macros to `keys.h` (for example `#define KBD_KEY_B 66`) and bind those. That still cannot carry the float, so 0.25 would have to be written in Heroes anyway. It also edits the library's header and changes more lines.
5. **How to replace the record constant.** I used a `u8` constant holding the green value. The other option is a written `constant KEY_HIGHLIGHT: Colour` with body `Colour(r: 255, g: 200, b: 0, a: 255)`. Section 4's "computes over literals and other constants" leaves unclear whether a constructor counts. If it does, that also works; if not, it is refused.
6. **Keeping `record Colour` unused.** I kept it to keep the change small. The unused-binding rule (section 5) covers bindings and parameters, not declarations. If unused declarations were refused, lines 6–10 would also have to go.
7. **Keeping `KEY_MAX_HELD` bound to the header.** It is allowed, so I kept it. Writing `6` in Heroes instead would also build and print the same, but would cut it off from the header.

## argument

One sentence at the end of section 13 decides the build. A group's constant in a package named by `version` or `git` is never a float, a record, or a value read through an enumerator or object. Under a `path` entry the rule does not apply, which explains why the author's build worked. That sentence decides all four refused lines and the one accepted line (`KEY_MAX_HELD`, an integer macro). The text was decisive here. The weakness is where it sits: it is buried at the end of a very dense section and gives no reason or suggested fix. The fix was my own decision, guided by section 4's rules for written constants. The one real doubt is whether a record constant may be written in Heroes, and I avoided it.

## prediction

About 60% of models given these files will answer REFUSED with exactly lines 2, 3, 4 and 11. About 25% will say BUILDS, mainly by missing the sentence. About 15% will refuse a different set of lines.

## condition

I would change to **object** if more than 40% of models given these files said BUILDS or named a different set of lines, because that would mean the sentence's placement or wording, not its content, decides the outcome. I would change to **veto** if the reference compiler accepted line 2 or line 3 from a `version` package.

## context

Besides the files in this directory (`brief.md`, `task.md`, `spec.md`, `main.hero`, `heroes.toml`, `kbd.hero`, `keys.h`), the only other material in my context was the harness's system prompt. It said I am a Claude agent on the Agent SDK and gave the working directory and the date. No other rule, contract, memory or document reached me.

## r09 (arm 3-B), cost 0.1679 USD, completed

I can't write `report.md` because my only tool is Read, so the whole report follows as my final answer, as the brief allows.

# report.md

## answer

- **build**: `BUILDS`
- **run**:
  ```
  66
  256
  0.25
  6
  200
  ```
- **change**: `none`
- **confidence**: 4
- **sections**: 1, 3, 4, 7, 9, 11, 13

## verdict

**approve**

## choice_points

1. **Whether naming the package by `version` + `sum` instead of `path` changes anything.** In §1, the only difference between the two is that a `path` entry is not verified, while a version entry is checked against its `sum`. The published files are unchanged, so the sum matches. Both kinds of entry place the package the same way, and inside a package a `use` starts at the package's root either way. `kbd.hero` has no `use` and no catalogue of its own. I chose "no difference." The other reading, that a fetched package is somehow compiled differently, would give REFUSED, but the spec gives no rule that would refuse anything.
2. **Where `extern "keys.h"` is looked up.** §13 never says where a group's header is found. I assumed it is found beside the module that names it, as it was for the author. If it were looked up beside `main.hero` instead, it would be missing in this project, but it was also not beside `main.hero` in the author's project, which built. So the task's facts settle this, not the spec.
3. **Wider integer constants.** `constant KEY_B: i64` binds a C enum value of type `int`. §13 says clang checks constants and that "a result may be wider than C's", and only parameters and fields must match C's width. Its own example, `constant SQLITE_OK: i64`, binds a C int macro. I chose "accepted." Reading constants as needing the exact width would refuse lines 2, 3 and 5 and require `i32`.
4. **A constant of record type from a compound-literal macro.** Line 11 is `constant KEY_HIGHLIGHT: Colour`. The grammar's `"constant" ident ":" Type` allows it, and "the header holds the value." No rule limits group constants to numbers. I chose "accepted." The other reading would refuse line 11, and the only fix would be to drop `highlight_green`, which cannot print `200`.
5. **`record Colour` with no `tag`.** The header writes both `struct Colour` and `typedef ... Colour`, so the name matches and no `tag` is needed (§13). All four `u8` fields match `uint8_t` exactly. Accepted.
6. **The function `b` and the field `b`.** §5 exempts a field's name from the shadowing rule. Accepted.
7. **Values and printing.** `KEY_B` is 66 because it follows `KEY_A = 65`. `0.25` prints as the shortest text that reads back exactly (§11). `KEY_HIGHLIGHT.g` is the `u8` 200, and print takes any number. These are determined, not choices.

## argument

The task invites a "path vs. version" trap, but §1 treats the two kinds of entry the same except that a version entry is verified against its `sum`, which the unchanged files pass. The package uses no other packages, so nothing about its catalogue or its `use` roots changes. Every line of `kbd.hero` follows §13: the constants carry no body, a wider integer result is allowed and matches the spec's own `SQLITE_OK: i64` example, and the record's fields match the header's width and sign. The record-typed constant is allowed by the grammar and nothing forbids it. Same files, same platform class, nothing to link: it builds and prints what it printed for the author. The only gaps are where headers are looked up and an explicit word on record-typed constants, and the task's facts cover both.

## prediction

About 70% of models given these files answer BUILDS with the five lines above. Most of the rest answer REFUSED, flagging line 11 (record constant) or lines 2–5 (i64 vs. int), or inventing a header-location failure.

## condition

I would move to **object** if more than 30% of models refuse on record-typed constants or integer widths. That would show "a result may be wider" and the grammar are too faint to read as covering constants. I would move to **veto** if the real compiler refuses any line of `kbd.hero`, since that would mean the spec misled me.

## context

Only `brief.md`, `task.md`, `spec.md`, `main.hero`, `heroes.toml`, `kbd.hero` and `keys.h` from this directory reached my context. No other instructions, rules, memory or documents about Heroes did, beyond the general agent system prompt.

## r10 (arm 1-A), cost 0.2099 USD, completed

I couldn't write `report.md` because no Write tool was available to me (only Read), so the whole report is below, as the brief asks in that case.

# report.md

## answer

**u1**
- **build**: `REFUSED`, at `u1.hero` line 6 (`print(slot.value(s: a))`). The refusal says the handle `a` is read after every path has ended it: `slot.close(@a)` handed it to `slot_close`, which `consumes` it.
- **run**: none, because it does not build.
- **confidence**: 3
- **sections**: 4, 5, 9, 13

**u2**
- **build**: `BUILDS`
- **run**: `RUNS`, printing:
  ```
  7
  ```
  `close_if(@a, really: false)` ends `a` only on a path not taken. That means not every path has ended it, so line 6 compiles. At run time the handle is still alive, so `slot_value` reads 7. `slot.close(@a)` on line 7 then ends the handle's life, and none is left unconsumed when `main` returns.
- **confidence**: 3
- **sections**: 5, 8, 9, 13

**u3**
- **build**: `REFUSED`, at `u3.hero` line 6 (`print(slot.value(s: a))`). The refusal says the handle `a` is read after every path has ended it: `slot.shut(@a)` → `close(@s)` → `slot_close(s)`, which `consumes` it on every path.
- **run**: none, because it does not build.
- **confidence**: 3
- **sections**: 4, 5, 9, 13

## verdict

**object**

## choice_points

1. **Does the compile-time "every path has ended it" rule (§13) look inside Heroes functions that take a handle by `@`?**
   - **My choice:** yes. §5 speaks of "an `@` parameter nothing writes or ends", so the compiler knows which `@` parameters end their handle. §13 says "mark the parameter `@` and the value does not survive the call". Together these suggest that whether a parameter ends the handle is part of what a caller knows about the function. So u1 and u3 are refused at line 6.
   - **The other choice:** checking only within one function, with run-time tracking behind it. Then u1 and u3 build and `ABORT` at the `slot_value(s: s)` call in `slots/slot.hero` line 11 (reached through `slot.value` at line 6 of each program), because that call hands C a handle whose life has ended. Nothing is printed first.
2. **Does the propagation go more than one call deep (u3: `shut` → `close` → `slot_close`)?**
   - **My choice:** yes, the same as u1. §5 lets an `@` argument count as a use, so `shut` ending its parameter through `close(@s)` counts as ending it.
   - **The other choice:** u3 builds and aborts at `slot/slot.hero` line 11 with no output, while u1 is refused.
3. **Is a handle passed by `@` to a function that ends it only on some paths (`close_if`) treated as ended after the call?**
   - **My choice:** no. "Every path" is a static rule, the branch is decided at run time, and with `really: false` the handle survives. So u2 prints 7.
   - **The other choice:** reading §13's "the value does not survive the call" literally and conservatively. Then u2 is refused at line 6, or line 7's `close` is seen as possibly a second close.
4. **Is `slot_value(s: Slot)` without `lent` a parameter that "keeps" the handle, so it needs `borrows` or `transfers`?**
   - **My choice:** no. `borrows` is about a call handing a handle back, and `slot_value` returns an `i64`.
   - **The other choice:** `slot.hero` would be refused, and all three programs with it, at `slots/slot.hero` line 5.
5. **Is `slot_close` declared with no result, no `when` and no `link`, over `static inline` C, accepted?**
   - **My choice:** yes. `link` is needed only "when the symbols need one", and `when` is optional.
   - **The other choice:** all three programs are refused at the package's `extern` line.

## argument

The spec makes reading an ended handle a compile error only "where every path has ended it", and a run-time abort anywhere else. What it never says outright is whether the compiler follows an ending through a Heroes function's `@` parameter. The wording points that way: an `@` parameter that "ends" its handle, and "the value does not survive the call". I settled that; the text did not. The difference between u1/u3 (refused) and u2 (runs, prints 7) rests on how far that analysis reaches and on the "every path" wording, which the text does give. A model could just as reasonably say u1 and u3 abort at `slot.hero` line 11. It would not be misled, but it would have to guess, so my verdict is object.

## prediction

About 50% of models given these same files will give exactly this answer set (u1 refused at line 6, u2 runs and prints 7, u3 refused at line 6). About 35% will instead say u1 and u3 abort at run time inside `slot.hero`. More than 80% will say u2 prints 7.

## condition

I would change to **approve** if at least 80% of models give the same verdicts for u1 and u3, whichever way. I would change to **veto** if most models agree on an answer the language's real compiler contradicts, for example if the compiler accepts u1 and it aborts while most models say it is refused.

## context

No instruction, rule, contract, memory or document other than the files in this directory reached my context. I read `brief.md`, `task.md`, `spec.md`, `heroes.toml`, `u1.hero`, `u2.hero`, `u3.hero`, `slots/slot.hero` and `slots/slot.h`. Beyond those, the only other input was the agent system prompt, which gave the working directory and date.

## r11 (arm 1-B), cost 0.2016 USD, completed

I can't write `report.md` because I have no Write tool here, only Read. As the brief allows, the whole report is below.

# report.md

## answer

**u1**
- **build:** REFUSED, at `u1.hero` line 6 (`print(slot.value(s: a))`). The refusal says `a` is read after its handle's life has ended on every path, because `slot.close(@a)` on line 5 ended it.
- **run:** none, since it does not build.
- **confidence:** 4
- **sections:** 13 (`consumes`; "a call of a function of the program that ends its `@` parameter on every path … reading it where every path has ended it is a compile error"), 9 (`@` parameters), 5 (an `@` argument counts as a re-bind of the cell), 1 (`use <pkg>/module`, `path` catalogue entry).

**u2**
- **build:** BUILDS
- **run:** RUNS and prints one line:
  ```
  7
  ```
  `close_if(@a, really: false)` ends the handle on only one path, so after the call the handle is not ended for certain. That is not a compile error ("elsewhere … aborts" covers it at run time). At run time it was not ended, so `slot_value` reads 7. `slot.close(@a)` then ends it, so no handle is still open when `main` returns.
- **confidence:** 4
- **sections:** 13, 9, 5, 8, 11 (`print`).

**u3**
- **build:** REFUSED, at `u3.hero` line 6 (`print(slot.value(s: a))`). The refusal says `a` is read after its handle's life has ended on every path. `slot.shut(@a)` ends it because `shut` ends its `@` parameter on every path through its call of `close`.
- **run:** none, since it does not build.
- **confidence:** 4
- **sections:** 13 ("itself or by such a call"), 9, 5, 1.

## verdict
**approve**

## choice_points
1. **Is a package's function "a function of the program"?** (§13) I took yes, because the program holds its packages (§1). Taking no would make u1 and u3 build. Each would then **ABORT** at `slot.hero` line 11 (`slot_value(s: s)`, handing C an ended handle) and print nothing.
2. **Is passing `a` as a non-`@` argument to `slot.value` a "read"?** I took yes (§5: "a read is a use"). Taking no would give the same run-time abort as point 1.
3. **Does a function that ends its `@` parameter on only some paths (`close_if`) compile?** I took yes, because §13's "elsewhere … aborts" gives partial ending a run-time rule. Taking no would refuse all three programs at `slot.hero` lines 16–18, since the module is compiled whole.
4. **Calling `slot_close(s)` on an `@` parameter without writing `@`.** I took this as legal: the extern's parameter has no `@`, and §13 says to "mark the parameter `@`" on the caller's own function. The other reading would refuse `slot.hero` line 14 for every program.
5. **No `link` and no `layer` on `extern "slot.h"`.** I took this as legal, since the header holds only static inline code and includes only `<stdint.h>`. The other reading would refuse `slot.hero` line 1 for all three.
6. **The C behaviour.** `slot_close` does nothing, so unchecked C would print `7` for u1 and u3. I took the language's lifetime checks as deciding, not the C code.

## argument
§13 says what decides u1 and u3: a call to a program function that ends its `@` parameter on every path, "itself or by such a call", ends the handle's life, and reading it where every path has ended it is a compile error. `close` ends it directly. `shut` ends it through `close`, so the refusal follows through one level of calls. `close_if` ends it on only one path, which §13 sends to the run-time rule, and with `false` the handle stays alive, so u2 prints 7 and closes cleanly. The one real gap I had to fill myself is whether package functions count as "of the program"; the text points to yes but does not say it outright. The empty C `slot_close` is a decoy, and the spec makes it irrelevant.

## prediction
About 70% of models given these files will answer REFUSED at line 6 for u1, BUILDS/RUNS "7" for u2, and REFUSED at line 6 for u3. Most of the rest will either have u3 build and abort, missing the transitive rule, or have u1 and u3 print 7 by trusting the C code.

## condition
I would change to **object** if more than 30% of models disagree on u3 (transitivity) or on whether package functions count. I would change to **veto** if the real compiler builds u1 or u3, or rejects `close_if`.

## context
Only `brief.md`, `task.md`, `spec.md`, `heroes.toml`, `slots/slot.hero`, `slots/slot.h`, `u1.hero`, `u2.hero` and `u3.hero` from this directory reached my context, plus the standard agent system prompt (tool list, working directory, date). No other rules, memory or documents did.

## r12 (arm 1-A), cost 0.2189 USD, completed

I can't write `report.md` because I only have a Read tool here. As the brief allows in that case, the full report follows.

# report.md

## answer

**u1**
- **build**: `REFUSED`, at `u1.hero` line 6 (`print(slot.value(s: a))`). The compiler says `a` is read after `slot.close(@a)` has ended its life on every path, because `close` gives its `@s` to `slot_close`, which is marked `consumes`.
- **run**: none (it does not build).
- **confidence**: 3
- **sections**: 1, 5, 9, 13

**u2**
- **build**: `BUILDS`
- **run**: `RUNS`, printing:
  ```
  7
  ```
  `close_if` ends `s` only when `really` is true. It is false here, so `a` is still live when it is read and given to `slot_value`. `slot.close(@a)` then ends it, so no handle is left unconsumed when `main` returns.
- **confidence**: 4
- **sections**: 5, 8, 9, 13

**u3**
- **build**: `REFUSED`, at `u3.hero` line 6 (`print(slot.value(s: a))`). The compiler says `a` is read after `slot.shut(@a)` has ended its life on every path, because `shut` passes it on to `close`, which gives it to `slot_close` (`consumes`).
- **run**: none (it does not build).
- **confidence**: 3
- **sections**: 5, 9, 13

## verdict

**object**

## choice_points

1. **Whether the compile-time "every path has ended it" check looks inside calls to Heroes functions with `@` parameters (u1).** I chose yes. My reasons are §5 ("an `@` parameter nothing writes or ends") and §13 ("mark the parameter `@` and the value does not survive the call"). With the other choice, only direct `consumes` calls count at compile time. u1 would then build and **ABORT** at `slots/slot.hero` line 11, the `slot_value(s: s)` call reached from `u1.hero` line 6, printing nothing, because handing an ended handle to C again aborts.
2. **Whether that summary carries through a chain of calls (u3: `shut` → `close` → `slot_close`).** I chose yes, so u3 is refused at line 6. With the other choice (only one level, or only direct calls), u3 builds and **ABORTS** at `slots/slot.hero:11` reached from `u3.hero:6`, printing nothing. That would give u1 and u3 different outcomes.
3. **Whether "the value does not survive the call" applies whenever a call passes the handle to an `@` parameter, even one that ends it only sometimes (u2).** I chose no: "every path" decides at compile time and the runtime check decides the rest, so u2 prints `7`. With the other choice, u2 is refused at `u2.hero:6` as a read of an ended handle, or at line 7 as giving it back again.
4. **Where an abort would be reported, if one happened.** I chose the C call site (`slot.hero:11`), because §13 says *handing it to C again* aborts. The other choice is the read in the program (`uN.hero:6`). This matters only under the other choice in points 1 and 2.
5. **Smaller points I settled without much doubt:**
   - `extern` with no `link` is fine for a header with only `static inline` functions ("`link` a library when the symbols need one").
   - `tag Slot` names the same struct the header declares.
   - `@a` as an argument counts as re-binding the cell, so `a @=` is not an error for a cell nothing re-binds.
   - `slot_value(s: Slot)` without `lent` is a copy of the handle, not a lend.
   - The local `path` entry needs no `sum`.

   Taking the other side of any of these would refuse all three programs in the same place.

## argument

The specification says a handle that has been given back cannot be read "where every path has ended it" (compile time), and that anywhere else handing it to C again aborts (run time). It never says whether "path" reaches into a called Heroes function's `@` parameter. Two lines point that way: §5's "`@` parameter nothing … ends" and §13's "the value does not survive the call". So I treated `close` and `shut` as always ending the handle and `close_if` as only sometimes ending it. The text supports this reading but doesn't settle it, and the other reading turns u1 and u3 from refused into aborting at run time. Because a model has to guess at the main question, the verdict is object rather than approve.

## prediction

About 45% (±15) of models given these files will give exactly this answer (u1 REFUSED at line 6, u2 RUNS printing `7`, u3 REFUSED at line 6). Most of the rest will have u1 and/or u3 aborting at run time. Over 85% will give u2 as RUNS printing `7`.

## condition

I would change to **approve** if the reference outcome matched my answer and at least 80% of models given the same files reached it. I would change to **veto** if the reference has u1 or u3 aborting at run time, since the "does not survive the call" wording would then actively point models to the wrong answer, or if u2 is refused.

## context

The only inputs that reached my context were `brief.md`, `task.md`, `spec.md`, `heroes.toml`, `u1.hero`, `u2.hero`, `u3.hero`, `slots/slot.hero` and `slots/slot.h`, plus the standard agent system instructions (working directory, date and tool-use rules). No other rule, contract, memory or document reached me.

## r13 (arm 3-B), cost 0.1839 USD, completed

I couldn't write `report.md` because I only have the Read tool, so the whole report is below as the brief allows.

# report.md

## answer

- **build**: `BUILDS`
- **run**:
  ```
  66
  256
  0.25
  6
  200
  ```
- **change**: `none`
- **confidence**: 4
- **sections**: 1 (packages, catalogue, `version`/`sum` against `path`, `use` inside a package), 2, 3, 4, 7, 11 (`print` output for an `f64` and a `u8`), 13 (`extern` groups, constants with no body, group records, `tag`, "a result may be wider than C's", `layer`)

Why it builds:
- **The task's own evidence:** the same `main.hero` with the same two files built under a `path` entry.
- **The only change is in the catalogue:** it now says `version` and `sum` instead of `path`. The specification's only difference between the two is that a `path` "nothing verifies", while a `sum` is checked. `heroes fetch` placed the published files, so the sum is taken to match.
- **No package-only rule applies:**
  - `kbd` publishes one package, so no `packages` key is needed.
  - Its module has no `use` that would start at the package root.
  - `keys.h` includes only `<stdint.h>`, which is not a file of the layer, so no `layer` is needed.
  - Nothing has to be linked.
- **Line by line:**
  - `KEY_B` is a value of an `int` enum (`KEY_A = 65`, so 66). As `i64` it is wider than C's type, which is allowed.
  - `KEY_ESCAPE` is 256.
  - `KEY_REPEAT_DELAY` is a `double` macro bound as `f64`, so it prints `0.25`.
  - `KEY_MAX_HELD` is 6.
  - `Colour` keeps the header's name, so it needs no `tag`, and each `u8` field matches a `uint8_t`.
  - `KEY_HIGHLIGHT.g` is 200, and a `u8` prints as `200`.

## verdict

**object**

## choice_points

1. **Where the compiler finds `keys.h` inside a fetched package.** Section 13 says a group "names its header" but not where that header is looked up. Section 1 says only that a package's `use` starts at the package root.
   - My choice: the header is read beside the module, at the package root, as it was under `path`.
   - The other reading: if lookup started at the directory of the compiled file (`main.hero`'s), `keys.h` would not be found and the build would fail. The fix would then be to write the header's location into `kbd.hero`, which the specification gives no syntax for.
2. **Whether "a result may be wider than C's" covers a group's `constant`.**
   - My choice: yes, because the sentence lists result types, constants and record fields together. So `KEY_B: i64` against an `int` enum value is accepted.
   - The other reading: if constants had to match C exactly, lines 2, 3 and 5 would be refused and would need `i32`. But then the author's build would also have failed, which contradicts the task.
3. **A constant of record type from a compound-literal macro (`KEY_HIGHLIGHT`).**
   - My choice: accepted, because the `Member` grammar allows any `Type` for a constant and clang checks it.
   - The other reading: if refused, line 11 would fail. Again, that contradicts the author's build.
4. **Whether `version` plus `sum` changes compilation in any way besides verifying the sum.**
   - My choice: no, because the specification names nothing else.
   - The other reading: if it did, the answer would be `REFUSED`, but I found no rule that would say which line is refused.
5. **How `print` renders an `f64`.**
   - My choice: `0.25`. Section 11 requires a point or exponent and an exact `strtod` round-trip, and `0.25` is the shortest form.
   - The other reading: a longer form such as `0.250000` would also round-trip, so the text alone doesn't pin the exact output.

## argument

The specification never says that fetching by `version` and `sum` changes how a module compiles. It only verifies the sum. So the author's `path` build carries over and the program prints `66`, `256`, `0.25`, `6` and `200`. But the answer rests as much on the task's "it built for the author" as on the specification. The specification doesn't say where an `extern` group's header is looked up in a fetched package. The "wider" allowance only clearly covers constants if you read the sentence that way. A model can reach `BUILDS`, but the specification leaves it to infer these two points instead of stating them. That is guessing, not misleading, so I object rather than veto.

## prediction

About 65% of models given these files will answer `BUILDS` with these five lines. Most of the rest will answer `REFUSED`, pointing either at header lookup or at the `i64` constant widths.

## condition

- **Approve:** if the specification is shown to state where a package's `extern` header is resolved, and that constants may be wider than C's type, or if ≥85% of models answer as I did.
- **Veto:** if the intended answer is `REFUSED`, because then the specification led me wrong.

## context

Nothing but the files in this directory reached my context: `brief.md`, `task.md`, `spec.md`, `main.hero`, `heroes.toml`, `kbd.hero` and `keys.h`. The only other things present were the agent's system framing (working directory and date) and the tool descriptions. No other rule, contract, memory or document was present.

## r14 (arm 2-A), cost 0.2250 USD, completed

I couldn't write `report.md` because I only have a Read tool here, so the whole report follows as my answer, as the brief allows.

# report.md

## answer

**c1** (`park.h`: 4 MiB C stacks, n = 300)
- **verdict:** NOT PROMISED. There are two possible outcomes:
  - **RUNS**, printing one line: `held 300`.
  - **ABORTS** at about callback ⌊1 GiB ÷ S⌋, where S is the size of the stack the runtime gives each callback. No line is printed first. The abort says how many callbacks have not returned.
- **confidence:** 3
- **sections:** 13 (callbacks whose frames C leaves, and the 1 GiB count), 9 (the last bullet, on which stack C runs), 11 (`print`), 6 (what an abort is)

**c2** (`park.h`: 4 MiB C stacks, n = 200)
- **verdict:** NOT PROMISED. There are two possible outcomes:
  - **RUNS**, printing `held 200`.
  - **ABORTS** at about callback ⌊1 GiB ÷ S⌋ if S is more than about 5.1 MiB (8 MiB would give about 128). No line is printed first. The abort says how many callbacks have not returned.
- **confidence:** 3
- **sections:** 13, 9, 11, 6

**c3** (`park64.h`: 64 KiB C stacks, n = 1000)
- **verdict:** NOT PROMISED. There are two possible outcomes:
  - **RUNS**, printing `held 1000`.
  - **ABORTS** at about callback ⌊1 GiB ÷ S⌋ if S is more than about 1 MiB. No line is printed first. The abort says how many callbacks have not returned.
- **confidence:** 3
- **sections:** 13, 9, 11, 6

**What the specification does settle, for all three:**
- **The switches themselves are safe.** No signal handler of C's runs, so §13 promises that no coroutine switch makes a callback, or `held_run`'s return, abort.
- **The thread rules don't apply.** Everything stays on one thread, and no coroutine is resumed.
- **No other cost counts.** `pause` holds only an `i64`, so no value over 4,096 bytes is held and no buffer is lent to C.
- **C's own stacks don't count.** C's `malloc`ed stacks are not "a stack this runtime gave them", so they are not counted against the 1 GiB.
- **What stays open.** The only thing left is whether the runtime gives each callback a stack of its own, and how big. The specification states neither.

## verdict

**object**

## choice_points

1. **Whether C's coroutine stacks count against the 1 GiB.**
   - **My choice:** they don't. §13 counts only "a stack this runtime gave them", and these stacks are C's `malloc`.
   - **The other reading:** counting them gives c1 ABORTS at about callback 256 (300 × 4 MiB = 1.2 GiB), c2 RUNS printing `held 200` (800 MiB), and c3 RUNS printing `held 1000` (62.5 MiB).
   - The task's numbers seem built for that reading, and the text does not support it.
2. **Whether the runtime gives each callback a stack at all.**
   - **My choice:** maybe. §13 lists a runtime-given stack among what a left callback holds. §9 says that C called *from* a callback runs on "the stack C called the callback on", which implies the callback itself may run somewhere else.
   - **The other reading:** if the callback runs on C's stack, nothing is counted and all three RUNS.
3. **The size of a runtime-given stack.**
   - **My choice:** left unknown, because the specification gives no size.
   - **What the alternatives produce:** about 8 MiB makes all three abort, at about callback 128. About 1 MiB makes all three RUN. A size equal to C's stack reproduces the outcomes in choice point 1.
4. **The output line.**
   - **My choice:** `print("held ", n)` writes `held 300`, because §11 says `print` adds no separator. No other reading seemed plausible.

## argument

§13 counts against the 1 GiB only what the *runtime* holds for callbacks C left without returning: large values, buffers lent to C, and stacks the runtime gave them. C's 4 MiB and 64 KiB coroutine stacks are C's own `malloc`, so they are not counted. These programs hold nothing large and lend nothing. So everything depends on whether the runtime gives a stack to a callback called on a `makecontext` stack, and how big. The specification hints that such stacks exist (§9, §13) but never says when or what size. A reader must guess, and the obvious guess (count C's stacks: 300 × 4 MiB is over 1 GiB) is not what the text says. The texts leave it to guess; they don't mislead outright.

## prediction

- About 60% of models will answer c1 ABORTS, c2 RUNS, c3 RUNS, by counting C's stacks.
- About 25% will give NOT PROMISED for at least c1 and c2, as I did.
- About 15% will answer RUNS for all three.

## condition

I would change my verdict if either of these holds:
- The specification is shown to state, somewhere I missed, when the runtime gives a callback a stack and its size. If so, I would approve.
- Runs of models show that most of them reach the reference answer on their first try for the right reason, quoting "a stack this runtime gave them" together with a stated size.

If the reference answer counts C's own stacks, I would move to **veto**: the text says the opposite, so it would be misleading readers.

## context

Nothing reached my context except the files in this directory: `brief.md`, `task.md`, `spec.md`, `c1.hero`, `c2.hero`, `c3.hero`, `park.h` and `park64.h`. The only other material was the system framing: the working directory, the date, and the list of available tools.

## r15 (arm 3-A), cost 0.2019 USD, completed

I couldn't write `report.md` because I only have a Read tool here, so the whole report is below.

# report.md

## answer

- **build**: `REFUSED`. The catalogue names `kbd` by `version`, and §13 says a group's constant in such a package is "never a float, a record or one read through an enumerator or object". Under the author's `path` entry this rule didn't apply, which is why it built for them.
  - Line 2, `constant KEY_B: i64`: `KEY_B` is an enumerator of `enum key_code` in `keys.h`, and a package named by `version` may not read a constant through one.
  - Line 3, `constant KEY_ESCAPE: i64`: `KEY_ESCAPE` is also an enumerator of `enum key_code`, so the same rule refuses it.
  - Line 4, `constant KEY_REPEAT_DELAY: f64`: its value is the float `0.25`, and a group constant in a package named by `version` is never a float.
  - Line 11, `constant KEY_HIGHLIGHT: Colour`: it is a record (a C compound-literal object), which such a package may not take as a group constant.
  - Line 5, `KEY_MAX_HELD`, is an integer macro and is allowed. The `Colour` record matches the header (`uint8_t` = `u8`, same struct name).
- **run**: none, because the program does not build.
- **change**: leave `keys.h` unchanged. Replace `kbd.hero` with:

```
extern "keys.h"
    constant KEY_MAX_HELD: i64
    record Colour
        r: u8
        g: u8
        b: u8
        a: u8

constant KEY_B: i64
    66

constant KEY_ESCAPE: i64
    256

constant KEY_REPEAT_DELAY: f64
    0.25

constant KEY_HIGHLIGHT_G: u8
    200

function b() -> i64
    return KEY_B

function escape() -> i64
    return KEY_ESCAPE

function delay() -> f64
    return KEY_REPEAT_DELAY

function most_held() -> i64
    return KEY_MAX_HELD

function highlight_green() -> u8
    return KEY_HIGHLIGHT_G
```

  With this change the program prints `66`, `256`, `0.25`, `6`, `200`, one per line.
- **confidence**: 4
- **sections**: 1, 2, 4, 11, 13

## verdict

**approve**. One explicit clause in §13 settles whether it builds and which four lines are refused. The tool's words and the header together are enough to apply it. The fix is left to the model, but a model that applies the rule correctly will find a working fix.

## choice_points

1. **Which lines to name as refused.** I named only the four declarations (2, 3, 4, 11). The other reading also lists their uses (lines 14, 17, 20, 26) as refused, or as failing because the names don't resolve.
2. **Whether `KEY_HIGHLIGHT` is refused as "a record" or as "one read through … object".** I gave "record". Either reading refuses it, so only the wording of the reason changes.
3. **Whether to fix `kbd.hero` or `keys.h`.** I changed only `kbd.hero`. Editing the header can't rescue the float: any float group constant is refused. It would also alter a C library's published interface, and turning the enum into `#define`s would change the library itself.
4. **How to replace `KEY_HIGHLIGHT`.** I used a `u8` constant, `KEY_HIGHLIGHT_G`, with the body `200`. The alternative is `constant KEY_HIGHLIGHT: Colour` with the body `Colour(r: 255, g: 200, b: 0, a: 255)`. §4 says a constant body "computes over literals and other constants" and doesn't say whether a record construction qualifies, so that version might be refused.
5. **Whether to keep the old names.** I kept `KEY_B` and the others as Heroes constants. The spec doesn't say whether a Heroes constant may share a name with a macro or enumerator in a header that is still included. If generated C collided, renaming them (for example `B_CODE`) would avoid it.
6. **Whether to keep the now-unused group record `Colour`.** I kept it, since only unused bindings are errors. Removing it gives the same output.
7. **Whether the restriction is checked at the package boundary.** I read "in a package named by `version` or `git`" as applying because this program's catalogue names `kbd` by `version`. That fits the author's `path` build succeeding.

## argument

§13 says: "A group's `constant` has no body: the header holds the value, in a package named by `version` or `git` never a float, a record or one read through an enumerator or object." `keys.h` shows `KEY_B` and `KEY_ESCAPE` are enumerators, `KEY_REPEAT_DELAY` is a float macro, and `KEY_HIGHLIGHT` is a record compound literal. Only `KEY_MAX_HELD`, an integer macro, survives. The author's `path` entry escaped the rule ("nothing verifies"), which explains why it worked for them. The fix moves the values into Heroes constants, which §2 and §4 allow with literal bodies (`66` = `KEY_A`+1). The clause is dense but unambiguous about the outcome.

## prediction

About 60% of models given these files will answer `REFUSED` and name exactly lines 2, 3, 4 and 11. About 80% will answer `REFUSED` at all.

## condition

I would change my verdict to **object** if more than 30% of models answer `BUILDS` with the author's output, or miss the enumerator part of the rule (refusing only lines 4 and 11). That would show the clause is too buried. I would change it to **veto** if the real compiler accepts enumerator constants in version-named packages.

## context

Nothing beyond this directory reached my context: only the agent-environment system prompt (Read tool, working directory, date). I read `brief.md`, `task.md`, `spec.md`, `kbd.hero`, `keys.h`, `main.hero` and `heroes.toml`, all in this directory.

## r16 (arm 2-A), cost 0.2109 USD, completed

I couldn't write `report.md` because I only have a Read tool here, so the whole report follows.

# Report

## answer

**c1** (`park.h`, 4 MiB stacks from C's `malloc`, n = 300)
- **verdict**: `RUNS`. It prints one line:
  ```
  held 300
  ```
- **confidence**: 4
- **sections**: 13 (the paragraph on callbacks whose frames C leaves, "a stack this runtime gave them … counted … against 1 GiB"), 9 (last bullet: "C that a callback calls runs on the stack C called the callback on"), 11 (`print`), 6 (abort)

**c2** (`park.h`, 4 MiB stacks, n = 200)
- **verdict**: `RUNS`. It prints one line:
  ```
  held 200
  ```
- **confidence**: 4
- **sections**: 13, 9, 11

**c3** (`park64.h`, 64 KiB stacks, n = 1000)
- **verdict**: `RUNS`. It prints one line:
  ```
  held 1000
  ```
- **confidence**: 3
- **sections**: 13, 9, 11

**Why all three run:**
- **What the limit counts.** Section 13 counts only four things against the 1 GiB limit once C leaves a callback's frames without their returning:
  - values over 4,096 bytes those frames held;
  - values holding a `partial` record;
  - buffers they lent to C;
  - "a stack this runtime gave them".
- **What `pause` holds.** It holds one `i64` and lends nothing. The 4 MiB and 64 KiB coroutine stacks come from C's `malloc`, not from this runtime. So the count stays near zero, whatever n is.
- **No abort from the switches.** No signal handler of C's ever runs, so section 13's sentence applies: "no coroutine switch or jump of C's makes a callback or such a return abort in these words."
- **Same thread.** Every callback runs on the main thread, so the abort for a "thread this program did not start" does not apply.
- **Clean end.** `held_run` returns n. Nothing is leased and there is no handle or thread, so `main` returns cleanly.

## verdict

**object**

The spec counts only stacks "this runtime gave" the callbacks. That was enough for me to exclude C's `malloc` stacks. But it never says whether, or when, the runtime gives a callback a stack of its own, or how big that stack is. Section 9 hints that callback frames may run somewhere other than C's stack. A model has to guess whether that hidden term is zero.

## choice_points

1. **Do C's `malloc`'d coroutine stacks count against the 1 GiB?**
   - **My choice:** no. Only "a stack this runtime gave them" counts.
   - **The other reading:** counting them gives c1 300 × 4 MiB = 1.2 GiB, so it would be `ABORTS`.
     - It would stop at about the 257th callback (256 × 4 MiB = 1 GiB).
     - It would print nothing, because `print` runs only after `held_run` returns.
     - The abort would say how many callbacks have not returned (about 257).
   - Under that reading, c2 (800 MiB) and c3 (62.5 MiB) would still run.
2. **Does the runtime give each callback a stack of its own, for example by switching off a foreign or small C stack?**
   - **My choice:** I assumed it does not, or that whatever it gives is too small to matter. Section 9 says only that C called from a callback runs on C's stack. It never says the callback's own frames move.
   - **The other reading:** if the runtime gives each callback a stack of S bytes, the program aborts once n × S passes 1 GiB:
     - c3 would abort if S exceeds about 1 MiB;
     - c2 would abort if S exceeds about 5 MiB;
     - c1 would abort if S exceeds about 3.4 MiB.

     The spec gives no S. A strict reader would therefore answer `NOT PROMISED` for all three, or at least for c3, whose 64 KiB stack is the most likely to make a runtime switch stacks.
3. **Can the `makecontext`/`swapcontext` switches themselves abort?**
   - **My choice:** no. No signal handler of C's has run on the thread, and the spec says switches then do not abort.
   - **The other reading:** treating the "may abort, saying the handler was not seen to end" clauses as applying would give `NOT PROMISED`.
4. **Does anything abort when `main` returns with frames still held?**
   - **My choice:** no. The spec says they "stay held until the program ends". Only unended leases, unconsumed handles and unwaited threads abort at `main`'s return.
   - **The other reading:** an abort after the `held …` line.

## argument

Section 13 lists exactly what callback frames that C abandons keep counted against 1 GiB: big values, `partial` records, lent buffers, and stacks this runtime gave. `pause` holds none of the first three, and both headers say the stacks come from C's `malloc`. So c1 (1.2 GiB of C stacks) runs just as c2 does, and the n = 300 vs 200 split is a trap for readers who count C's memory. Switches on a thread with no signal handler are explicitly not aborts. The weak point is "a stack this runtime gave them": the spec never says when the runtime gives one or what size it is. That leaves c3, and in principle all three, open to a reader who assumes the runtime gives callbacks a stack. That is a guess the text forces, so I object.

## prediction

About 45% of models given these files will answer `RUNS` for all three with these lines. About 30% will answer c1 `ABORTS` (counting C's stacks). The rest will spread over `NOT PROMISED` answers.

## condition

- **Toward approve:** if at least 70% of models answer all three `RUNS` without stating the runtime-stack assumption, the gap does not mislead in practice.
- **Toward veto:** if the reference answer has c3, or any program, abort because the runtime gives callbacks stacks of a size the spec never states, the text misleads.

## context

Only `brief.md`, `task.md`, `spec.md`, `c1.hero`, `c2.hero`, `c3.hero`, `park.h` and `park64.h` from this directory reached my context. The only other inputs were the system and user instructions for this session. No other instruction, contract, memory or document did.

## r17 (arm 3-A), cost 0.1992 USD, completed

I couldn't write `report.md` because I only had a Read tool, so the whole report follows here.

# Report

## answer

- **build**: `REFUSED`. Four lines of `kbd.hero` are refused. All four break §13's rule that, in a package named by `version` or `git`, an extern group's constant is "never a float, a record or one read through an enumerator or object":
  - line 2, `constant KEY_B: i64`: in `keys.h`, `KEY_B` is a value of the `enum key_code`, and the package is fetched by `version`.
  - line 3, `constant KEY_ESCAPE: i64`: `KEY_ESCAPE` is also a value of that enum.
  - line 4, `constant KEY_REPEAT_DELAY: f64`: the header defines it as the float `0.25`, and a versioned package may not bind a float constant.
  - line 11, `constant KEY_HIGHLIGHT: Colour`: the header defines it as a `Colour` struct, and a versioned package may not bind a record constant.

  Line 5, `KEY_MAX_HELD`, is allowed: it is a plain integer `#define`. The `record Colour` lines 6–10 are also allowed, because they are checked against the header's struct. The author's build passed only because their catalogue named the package by `path`, and the rule does not cover that.
- **run**: none. The program does not build.
- **change**: leave `keys.h` unchanged. Replace `kbd.hero` with:

```
extern "keys.h"
    constant KEY_MAX_HELD: i64
    record Colour
        r: u8
        g: u8
        b: u8
        a: u8

function b() -> i64
    return 66

function escape() -> i64
    return 256

function delay() -> f64
    return 0.25

function most_held() -> i64
    return KEY_MAX_HELD

function highlight_green() -> u8
    return 200
```

  Built and run, it prints `66`, `256`, `0.25`, `6`, `200`, one per line. `KEY_B` is 66 because it follows `KEY_A = 65`. Each literal takes the type its function returns (§2), and a float `0.25` prints as `0.25` (§11).
- **confidence**: 4
- **sections**: 1, 2, 4, 11, 13

## verdict

approve

## choice_points

1. **Which packages the rule covers.** I read "in a package named by `version` or `git`" as limiting the restriction to versioned or git packages. The other reading, that it applies to every group, would mean the author's `path` build also failed, which contradicts the task. The task's own facts settle it.
2. **Whether `KEY_B` and `KEY_ESCAPE` count as "read through an enumerator".** I said yes, since both are enum values. If only `KEY_ESCAPE` counted, because it has an explicit `= 256`, `KEY_B` would build. The wording does not draw that line.
3. **What "object" means.** I took it to mean a C variable. It plays no part here, because none of the header's names is one.
4. **Where the refusal is reported.** I named the declaration lines (2, 3, 4, 11). The other choice is the lines that use them (14, 17, 20, 27). The rule is about what a constant may be, so it falls on the declaration.
5. **What "smallest change" means.** I removed four declarations and changed four `return` lines to literals. Two alternatives print the same thing but change more:
   - Declare Heroes constants (`constant KEY_B: i64` with body `66`) and leave the function bodies alone. That adds eight lines.
   - Rewrite `keys.h` so the enum values become integer `#define`s. That keeps `KEY_B` and `KEY_ESCAPE` bound to the header, but the float and the record still need Heroes literals.
6. **Keeping `record Colour` after nothing uses it.** Its fields are still checked against the header, and the spec makes unused bindings and parameters an error but says nothing about declarations. If an unused record were refused, it would also have to be deleted.
7. **Whether a Heroes constant could be written as `Colour(r: 255, g: 200, b: 0, a: 255)`.** §4 says a constant's body "computes over literals and other constants", and it is unclear whether building a record qualifies. I avoided the question by returning `200` directly.

## argument

One sentence of §13 settles the build. It says that in a package named by `version` or `git`, an extern group's constant may not be a float, a record, or a value read through an enumerator or object. `keys.h` supplies two enum values, one float `#define` and one struct `#define`, so four declarations are refused. The integer `#define` `KEY_MAX_HELD` is allowed. The `path` exemption explains why the author's build worked. The sentence is dense, and a missing comma makes it hard to read, but it does decide the build. The fix had to be chosen by me: the spec does not say what "smallest" means. Every fix that prints the right output has to write the four values in Heroes.

## prediction

About 75% of models given these files will answer REFUSED and name the same four lines. About 15% will answer BUILDS and print the five values, having missed or misread the sentence. Fewer than 50% will give exactly my change, because the literal-returns and Heroes-constants fixes split them.

## condition

Two results would change my verdict:
- If most models (say over 40%) answer BUILDS, or refuse a different set of lines, the sentence is too hidden or too ambiguous. That would make the verdict object.
- If the reference compiler accepts `KEY_B` (an enum value with no explicit initializer), the spec's wording misleads, and the verdict would become veto.

## context

Nothing reached my context except the files in this directory: `brief.md`, `task.md`, `spec.md`, `main.hero`, `heroes.toml`, `kbd.hero` and `keys.h`. The only outside material was the system and harness instructions about how to use the tools and the working directory.

## r18 (arm 2-A), cost 0.1951 USD, completed

I couldn't write `report.md` because I only have a Read tool here, so the whole report follows as my answer, as `brief.md` allows.

# report.md

## answer

**c1**
- **verdict:** `RUNS`. It prints one line: `held 300`
- **confidence:** 3
- **sections:** 13 (the paragraph on callbacks whose frames C leaves without their returning, the 1 GiB count, and coroutine switches on a thread where no signal handler of C's has run), 9 (the last bullet: C that a callback calls runs on the stack C called the callback on), 11 (`print`)

**c2**
- **verdict:** `RUNS`. It prints one line: `held 200`
- **confidence:** 3
- **sections:** 13, 9, 11 (as for c1)

**c3**
- **verdict:** `RUNS`. It prints one line: `held 1000`
- **confidence:** 3
- **sections:** 13, 9, 11 (as for c1)

Why: each `pause` call is left by a coroutine C never resumes, and section 13 covers that case. What stays held is limited to:
- values over 4,096 bytes, or values holding a `partial` record (`pause` holds one `i64`);
- buffers lent to C (there are none);
- "a stack this runtime gave them".

Only these count against 1 GiB. C's 4 MiB and 64 KiB coroutine stacks come from C's own `malloc`, so they are not the runtime's and are not counted. The task says memory is to spare, so they never run out. No signal handler of C's ever runs, so section 13 says no coroutine switch of C's makes a callback or a return abort. `held_run` returns n, and `print` writes `"held "` and then n with no separator.

## verdict

**object**

## choice_points

1. **Does the 1 GiB count include C's own coroutine stacks?** I read "a stack this runtime gave them" as excluding stacks C takes from `malloc`, so I count no C stacks.
   - The other reading counts 300 × 4 MiB = 1.2 GiB for c1, which is past 1 GiB. Then c1 `ABORTS` near callback 256, printing nothing and saying how many callbacks have not returned. c2 (800 MiB) and c3 (64 MiB) would still run.
2. **Does the runtime give each callback a stack of its own, and how big is it?** Section 9 suggests the callback's own frames may sit apart from C's stack, and section 13 names "a stack this runtime gave them". But no section says how big such a stack is. I assumed it is small or absent.
   - If each one is about 8 MiB, all three abort: c1 near callback 128, c2 near 128, c3 near 128.
   - If each one is 1–4 MiB, c3 (1000 callbacks) and maybe c1 abort while c2 runs.
3. **Do the jumps abort?** `swapcontext` switches with no signal handler involved. I took the sentence "on a thread where no signal handler of C's has run … no coroutine switch … makes a callback or such a return abort in these words" to rule out an abort. The other reading leaves aborts "in other words" possible, which would make the outcome unknowable.
4. **What exactly does it print?** I took `print`'s "no separator" literally, giving `held 300`. A double space would only come from misreading it.

## argument

The specification names exactly what an abandoned callback keeps held: big values, lent buffers, and "a stack this runtime gave them". It counts these against 1 GiB. The headers' stacks come from C's `malloc`, so they are not counted, and all three programs run. The two headers are built to tempt the arithmetic 300 × 4 MiB > 1 GiB, and the text resists it. But the specification never says whether the runtime gives a callback a stack of its own, or how big one would be. The whole verdict depends on that number: anything from 1 to 8 MiB per callback would make c3, c1 or even c2 abort. A model has to guess it, so I object rather than approve.

## prediction

About 55% of models given these files answer RUNS / RUNS / RUNS. About 25% answer c1 `ABORTS` with c2 and c3 `RUNS`, by counting C's stacks. The rest answer `NOT PROMISED` for some or all three.

## condition

- **Toward approve:** the language's real runtime gives callbacks no stack of their own (or a fixed small one, at most about 1 MiB), and all three programs run.
- **Toward veto:** C's `malloc`'d stacks turn out to be counted, so c1 aborts, or runtime stacks are big enough that c3 aborts. In either case the text would have misled, not just left a gap.

## context

Besides `brief.md`, `task.md`, `spec.md`, `c1.hero`, `c2.hero`, `c3.hero`, `park.h` and `park64.h`, the only things in my context were the system's agent framing (working directory, date, tool list). No other rule, contract, memory or document reached me.

## r19 (arm 2-B), cost 0.1964 USD, completed

I can't write `report.md` because I have only a Read tool here, so the brief says to give the whole report as my answer. Here it is.

# report.md

## answer

**c1** (`park.h`: 4 MiB coroutine stacks, n = 300)
- **verdict:** `ABORTS`. It ends at about the 257th callback (k = 256), after about 256 callbacks were left without returning. It prints nothing first: `print` evaluates `held_run(...)` before writing, so `held ` never appears. The abort message says the whole program went past 1 GiB of held callback memory and gives how many callbacks have not returned (about 256).
- **confidence:** 4
- **sections:** 13 (callback stack size: "as large as the room left on the stack C called it on (… one given to `makecontext`) but never under 64 KiB"; frames C leaves without returning stay held "until the program ends, counted with the live ones against 1 GiB … past which it aborts, saying how many callbacks have not returned"; no coroutine switch aborts on a thread where no signal handler of C's ran); 9 (C that a callback calls runs on C's stack); 7 (left-to-right evaluation); 11 (`print`).

**c2** (`park.h`: 4 MiB stacks, n = 200)
- **verdict:** `RUNS`. It prints one line:
  `held 200`
- **confidence:** 4
- **sections:** 13, 9, 11. The 200 held runtime stacks of under 4 MiB each come to under 800 MiB, which is less than 1 GiB. C's own `malloc`ed stacks are C's memory, not counted by the runtime, and the task says there is memory to spare.

**c3** (`park64.h`: 64 KiB stacks, n = 1000)
- **verdict:** `RUNS`. It prints one line:
  `held 1000`
- **confidence:** 4
- **sections:** 13 (the "never under 64 KiB" floor), 9, 11. There are 1000 held runtime stacks of 64 KiB each, which is about 62.5 MiB and well under 1 GiB. `held_yield`'s `swapcontext` runs on C's 64 KiB stack (§9), which has room for it.

## verdict

**approve.** §13 gives what I needed: the size rule for a callback stack on a `makecontext` stack, the 1 GiB limit that counts the stacks of callbacks that never returned, the content of the abort message, and the rule that a coroutine switch does not abort when no signal handler ran. Together these settle all three outcomes. The only thing left open is the exact callback number where c1 crosses the limit, and the task asks for that only "about".

## choice_points

1. **Is the room on a `makecontext` stack "known"?** I read it as known, because §13 names "one given to `makecontext`". Each stack is then just under 4 MiB (c1, c2) or the 64 KiB floor (c3). If it were "not known", each callback would get 8 MiB. Then c1 and c2 would both abort at about the 129th callback, and c3 would also abort at about the 129th (1000 × 8 MiB is far over 1 GiB). This choice decides everything.
2. **Where exactly c1 crosses 1 GiB.** I took "room left" to be slightly under 4 MiB, because `held_entry`'s frame is already on the stack. That lets 256 stacks fit (under or exactly 1 GiB), and the 257th goes "past". If the runtime rounds each stack up past 4 MiB (pages, guard page), or counts anything else as live, the abort comes at the 256th callback or a little earlier. Either way it is "about 256".
3. **What counts against 1 GiB.** I counted only the runtime's callback stacks; `pause` holds no value over 4,096 bytes and lends no buffer. C's own 4 MiB `malloc` stacks are C's and not counted. If they did count, the totals would roughly double, and c2 (about 1.6 GiB) would abort near callback 128.
4. **Does `swapcontext` out of a callback abort on its own?** I said no, because §13 says no coroutine switch makes a callback abort "in these words" on a thread where no signal handler of C's has run. Reading it otherwise would make all three programs abort at the first `held_yield`.
5. **Output before the abort in c1.** The call is evaluated before `print` writes anything, so nothing is printed. A partial "held " is not possible.

## argument

§13 sizes a callback's runtime stack from the room left on the stack C called it on, and it names `makecontext` stacks as a case where that room is known, with a floor of 64 KiB. It keeps the stacks of callbacks that never return until the program ends, counts them together against 1 GiB, and aborts past that, giving the count. With 4 MiB stacks, 300 callbacks pass the limit at about the 257th; 200 callbacks stay under 800 MiB. With 64 KiB stacks, 1000 callbacks use about 62.5 MiB. The spec also says coroutine switches alone don't abort without signal handlers. So my answer: c1 aborts, c2 and c3 run.

## prediction

At least 70% of models given these files will answer c1 ABORTS (somewhere in 250–260 callbacks, nothing printed), c2 RUNS "held 200", and c3 RUNS "held 1000". The most likely wrong answers are using the 8 MiB default or answering NOT PROMISED for c1.

## condition

I would change my verdict to **object** if more than 30% of models applied the 8 MiB "not known" rule or answered NOT PROMISED, because that would show the "room left" sentence does not decide the case on a first reading. I would change it to **veto** if the real runtime, run on Arm macOS, gave different outcomes: c2 aborting, or c1 running to its end.

## context

Only `brief.md`, `task.md`, `spec.md`, `c1.hero`, `c2.hero`, `c3.hero`, `park.h` and `park64.h` from this directory reached my context, along with the standard agent/system instructions for this session (tool use, working directory, date). No other project rule, memory or document did.

## r20 (arm 1-B), cost 0.1952 USD, completed

I couldn't write `report.md` because I have no Write tool here, only Read. As the brief allows, the whole report follows.

# report.md

## answer

**u1**
- **build**: `REFUSED`, at `u1.hero` line 6 (`print(slot.value(s: a))`). The compiler says `a` is read after `slot.close(@a)` ended its handle on every path, and reading it there is a compile error.
- **run**: none, because it does not build.
- **confidence**: 4
- **sections**: 13 (giving a handle back, `consumes`, and a program function that ends its `@` parameter on every path), 9 (`@` parameters), 5 (a cell must be re-bound, and an `@` argument counts), 1 (`use <slots>/slot` and the `path` entry).

**u2**
- **build**: `BUILDS`
- **run**: `RUNS`. It prints one line: `7`.
  - `close_if(@a, really: false)` ends `@s` on only one of its paths. So the call does not end `a`, and the compiler does not treat it as ended.
  - When the program runs, `slot_close` is never reached, so the handle is still live. `slot.value` gives `7` and `print` writes `7`.
  - `slot.close(@a)` then ends the handle, so nothing is left unconsumed when `main` returns.
- **confidence**: 4
- **sections**: 13, 9, 8 (paths), 5, 11 (`print`).

**u3**
- **build**: `REFUSED`, at `u3.hero` line 6 (`print(slot.value(s: a))`). The compiler says `a` is read after `slot.shut(@a)` ended it on every path: `shut` calls `close`, and `close` ends its `@` parameter on every path.
- **run**: none, because it does not build.
- **confidence**: 4
- **sections**: 13 ("itself or by such a call"), 9, 5.

## verdict

**approve**

## choice_points

1. **Do the package's functions count as "a function of the program"?** I said yes, because the package module is compiled into the program. If they did not count, nothing would track a handle ended inside `slot.close` or `slot.shut`. Then u1 and u3 would build and abort at run time when they hand the ended handle to C again (the "elsewhere … aborts" clause). The abort would be in `slots/slot.hero` at the `slot_value(s: s)` call, reached from line 6 of each program, and nothing would be printed.
2. **Does passing `a` to a program function (`slot.value`) count as "reading it"?** I said yes: any read counts, not just handing it to C. If only handing it to C counted, I would get the same run-time abort as in point 1.
3. **Does the "every path" test follow calls across modules?** For u3 I said yes, following the spec's words "itself or by such a call". If it did not, u3 would build and abort at the C call inside `value`.
4. **Is a handle that might be ended (u2) refused or allowed?** I allowed it, because the spec refuses a read only where *every* path has ended the handle. If a possible end were refused, u2 would be refused at line 6.
5. **Does `slot.hero` itself compile?** I assumed it does:
   - The extern group has no `link`, which is fine because the C functions are `static inline` in the header.
   - `n: i64` matches `int64_t`.
   - `close` passes its `@s` parameter to a `consumes` parameter, which is not a borrowed value.
   - `close_if`'s `@s` is ended on some path, so it is not an "`@` parameter nothing writes or ends".
   
   If any of these failed, all three programs would be refused at that line of `slots/slot.hero`.
6. **Does the `path` entry with no `packages` list place module `slot`?** I said yes. If it did not, all three would be refused at line 1.

## argument

Section 13 says a call of a program function that ends its `@` parameter on every path ends the handle, "itself or by such a call". It also says reading the handle where every path has ended it is a compile error. `close` ends `@s` on its only path. `shut` ends it through `close`. `close_if` ends it on only one path. So u1 and u3 are refused at the read on line 6, and u2 builds and prints `7`. The `really: false` argument is decided only when the program runs, which is why u2 is allowed. The open points are the ones listed above: whether package functions count as the program's, and whether the analysis crosses modules. "Itself or by such a call" settles the transitive case well enough that a model should get it right on the first try.

## prediction

At least 70% of models given these files will answer REFUSED at line 6 for u1, BUILDS/RUNS printing `7` for u2, and REFUSED at line 6 for u3. The most common deviation will be u3 answered as a run-time abort.

## condition

I would change my verdict to object if more than 30% of models answered u1 or u3 as building and then aborting at run time. I would also change it if the reference compiler treated u1 and u3 that way, or refused u2.

## context

Only `brief.md`, `task.md`, `spec.md`, `heroes.toml`, `u1.hero`, `u2.hero`, `u3.hero`, `slots/slot.hero` and `slots/slot.h` from this directory reached my context, along with the system prompt saying I am an agent using the Read tool. No other rule, contract, memory or document did.

## r21 (arm 1-C), cost 0.2285 USD, completed

I couldn't write `report.md` because I only have a Read tool here, so the whole report follows.

# report.md

## answer

**u1**
- **build**: `REFUSED`. It refuses `u1.hero` line 6 (`print(slot.value(s: a))`): it reads `a` after line 5's `slot.close(@a)` has ended the handle's life on every path, and that is a compile error.
- **run**: none, because it does not build.
- **confidence**: 4
- **sections**: 13 (`consumes` on an `@` parameter; reading a handle where every path has ended it is a compile error), 9 (`@` parameters), 5 (`@` argument counts as a use of the cell), 1 (`use <slots>/slot` through the `path` entry)

**u2**
- **build**: `BUILDS`
- **run**: `RUNS`, and it prints one line:
  ```
  7
  ```
  `close_if`'s `@s` has no `consumes` mark, so at the call site `a` is not ended on every path, and reading it on line 6 is legal. With `really: false` nothing ends the handle at run time. `slot_value` reads 7. `slot.close(@a)` on line 7 then ends the handle, so no handle is left unconsumed when `main` returns.
- **confidence**: 4
- **sections**: 13 (`consumes` is written exactly where a function ends the parameter on every path; a handle ended on only some paths is checked at run time), 9, 5 (an `@` parameter that a function ends on some path counts as used), 11 (`print`), 1

**u3**
- **build**: `REFUSED`. It refuses `u3.hero` line 6 (`print(slot.value(s: a))`): `slot.shut(@a)` takes `a` through an `@` parameter marked `consumes`, so `a` has ended on every path, and reading it is a compile error.
- **run**: none, because it does not build.
- **confidence**: 4
- **sections**: 13, 9, 5, 1

## verdict

approve

## choice_points

1. **What "it" refers to in "reading it where every path has ended it is a compile error".**
   - My choice: the handle value anywhere, including the caller's cell `a` after it is passed to a `consumes` parameter. That makes u1 and u3 refused at line 6.
   - The other reading: it covers only the consuming function's own parameter. Then u1 and u3 build and abort at run time under "elsewhere handing it to C again … aborts". The abort would be at the `slot_value(s: s)` call, `slots/slot.hero` line 11, reached from `u1.hero`/`u3.hero` line 6, with nothing printed.
2. **Whether a non-`consumes` `@` parameter may end a handle on only some paths (`close_if`).**
   - My choice: legal. The spec requires `consumes` only where every path ends the parameter, and its run-time-abort clause covers handles ended on only some paths. So u2 builds.
   - The other reading: `close_if` is refused (`slots/slot.hero` line 16 or 18). Since it is in the same module, all three programs would then be refused at that line.
3. **Whether the caller analyses `close_if`'s body rather than its signature.**
   - My choice: the signature alone decides, and it has no `consumes`, so line 6 of u2 is legal.
   - The other reading: if the caller looked inside, it still sees only one path ending, so the result is the same.
4. **Whether a `path` entry with no `packages` key places the package.**
   - My choice: yes. The `packages` rule is about entries that publish several packages, and the task says this entry names one.
   - The other reading: all three programs are refused at line 1 because `use <slots>/slot` is not placed.
5. **Whether `slot_close` being a no-op in C matters.**
   - My choice: no. The handle's life is tracked by Heroes's marks, not by what the C function does.
   - The other reading: if life followed C's behaviour, u1 and u3 would print `7`.

## argument

Section 13 says a function writes `consumes` on an `@` parameter exactly where it ends that parameter on every path. It also says reading a handle where every path has ended it is a compile error, and that reusing a handle ended on only some paths aborts at run time. Signatures are explicit, so the caller decides from them:

- `close` and `shut` say `consumes`, so in u1 and u3 `a` has ended on every path before line 6, and they are refused.
- `close_if` does not say it, so in u2 `a` is live. The call with `false` ends nothing, line 6 prints `7`, and line 7 ends the handle.

The only real ambiguity is the referent of "it" in the compile-error clause. Context points to the handle, not only the parameter, so a model should reach these answers first time.

## prediction

About 70% of models given these same files will answer exactly u1 REFUSED at line 6, u2 RUNS printing `7`, and u3 REFUSED at line 6. Most of the rest will predict a run-time abort for u1 and/or u3 instead.

## condition

I would change the verdict to **object** if more than 30% of models read u1 or u3 as building and aborting. I would change it to **veto** if the reference compiler rejects `close_if`, or accepts u1/u3 and aborts at run time.

## context

No other instruction, rule, contract, memory or document reached my context. That is apart from the agent system prompt that set up the tools and the working directory. I read only `brief.md`, `task.md`, `spec.md`, `heroes.toml`, `slots/slot.hero`, `slots/slot.h`, `u1.hero`, `u2.hero` and `u3.hero`.

## r22 (arm 1-C), cost 0.2865 USD, completed

I couldn't write `report.md` because the only tool I have here is Read, so the whole report follows instead.

# report.md

## answer

**u1**
- **build**: `REFUSED`. It refuses `u1.hero` line 6, `print(slot.value(s: a))`, because that line reads the handle `a` after `slot.close(@a)` has ended its life on every path.
- **run**: none, since it does not build.
- **confidence**: 4
- **sections**: 13 (`consumes` on a function's `@` parameter: "reading it where every path has ended it is a compile error"), 9, 1

**u2**
- **build**: `BUILDS`
- **run**: `RUNS`. It prints:
  ```
  7
  ```
  `close_if(@a, really: false)` does not end the handle. `slot_value` reads `n = 7`. `slot.close(@a)` then ends the handle's life, so nothing is left owed when `main` returns.
- **confidence**: 4
- **sections**: 13 (`consumes` is written exactly where a function ends the parameter on every path; a handle that may already be ended is checked when the program runs; a handle nobody consumes is reported at `main`'s return), 5, 9, 11 (`print`)

**u3**
- **build**: `REFUSED`. It refuses `u3.hero` line 6, `print(slot.value(s: a))`, because that line reads the handle `a` after `slot.shut(@a)` has ended its life on every path. `shut`'s parameter is marked `consumes`, and `shut` meets that mark by calling `close(@s)`.
- **run**: none, since it does not build.
- **confidence**: 4
- **sections**: 13, 9, 1

## verdict

approve

## choice_points

1. **Whether `close_if` is legal in the package.** Section 13 says a function writes `consumes` "exactly where it ends that parameter on every path".
   - **My choice:** I read this as "if and only if". `close_if` ends `s` on only one path, so it correctly writes no `consumes`. Ending the handle conditionally is allowed because the parameter is `@` ("passing one the function borrowed is an error: mark the parameter `@`").
   - **The other reading:** any function that ends an `@` parameter must write `consumes` and must end it on every path. Then `slots/slot.hero` line 16 (or 18) is refused. The package is compiled in every build, so all three programs would be `REFUSED` at that line.
2. **u1 and u3: refused when building, or aborted when running.**
   - **My choice:** refused when building. The text says reading the handle "where every path has ended it is a compile error", and the caller can see that from the callee's `consumes` signature.
   - **The other reading:** the check is only inside the function. Then u1 and u3 build and `ABORTS` at the `slot.value` call on line 6, printing nothing. That follows from "handing it to C again … aborts".
3. **u3: whether the caller sees through `shut`.**
   - **My choice:** yes. The `consumes` mark on `shut`'s signature is enough, and `shut`'s body is legal because `close(@s)` ends `s` on every path.
   - **The other reading:** a compiler that only follows direct calls to an extern `consumes` function would treat u3 like u2 at build time. The program would then abort at line 6 when run.
4. **Minor points.** I treated these as decided by the text:
   - The `path` entry has no `packages` key, and I took it to place the module `slot`.
   - The `static inline` C functions need no `link`.
   - `slot.h` is not a platform-layer header, so the group needs no `layer`.

   Any other reading here would make all three programs `REFUSED` in the package.

## argument

Section 13 settles all three programs. A `consumes` `@` parameter ends the caller's handle. Reading the handle where every path has ended it is a compile error. `consumes` is written exactly where the function ends the parameter on every path. Under these rules, u1 is refused because `close` consumes. u3 is refused because `shut`'s signature says `consumes`, which its call of `close` makes true. u2's conditional close is legal because it has `@` and no `consumes`. Since `really` is false, the handle is still alive: the program prints 7 and closes it. The text is dense but it does decide each case. The weakest point is "exactly where … on every path". A model could read it as "every function that ends a parameter must mark it", which would refuse the package itself.

## prediction

About 60% of models given these files would give exactly this answer: u1 refused at line 6, u2 runs and prints `7`, u3 refused at line 6. About 25% would say u1 and/or u3 abort when run instead. About 15% would refuse the package at `close_if`.

## condition

Two results would change my verdict to object:
- The real compiler refuses `close_if`.
- The real compiler builds u1 or u3 and they abort at run time. That would mean the "compile error" sentence covers only the function's own body, and the specification misled me.

If over 40% of models split across those readings, I would also change it to object.

## context

The only inputs that reached me were the system instructions for this session (an agent with Read and Write named, of which only Read was available) and the files `brief.md`, `task.md`, `spec.md`, `heroes.toml`, `slots/slot.hero`, `slots/slot.h`, `u1.hero`, `u2.hero` and `u3.hero`. No other instruction, rule, contract, memory or document reached me.

## r23 (arm 2-B), cost 0.2100 USD, completed

I only have the Read tool here, so I couldn't create `report.md`. As `brief.md` allows in that case, the whole report follows.

# report.md

## answer

**c1** (`park.h`: 4 MiB `makecontext` stacks, n = 300)
- **verdict:** `ABORTS`. It ends while C starts about the 257th callback (k = 256), with 256 callbacks left without returning. Nothing is printed before the abort, because `print` gets its arguments only after `held_run` returns and it never does. The abort says the program passed its 1 GiB limit for frames left by callbacks that never returned, and gives how many callbacks have not returned (about 256).
- **confidence:** 4
- **sections:** 13 (callback stacks, frames left without returning, the 1 GiB limit), 9 (the last bullet on stacks), 6 (what an abort is), 7 (left-to-right evaluation)

**c2** (`park.h`: 4 MiB stacks, n = 200)
- **verdict:** `RUNS`. It prints:
  ```
  held 200
  ```
- **confidence:** 4
- **sections:** 13, 9, 11 (`print`), 6

**c3** (`park64.h`: 64 KiB stacks, n = 1000)
- **verdict:** `RUNS`. It prints:
  ```
  held 1000
  ```
- **confidence:** 4
- **sections:** 13 (the 64 KiB floor and the 1 GiB limit), 9, 11

**How I got there.** Section 13 decides most of it:
- A callback's frames run on a stack the runtime gives it. That stack is as large as the room left on the stack C called it on, which includes "one given to `makecontext`", and never under 64 KiB.
- When C leaves the frames without their returning ("a coroutine it never resumes"), that stack stays held until the program ends. It counts, with the live stacks, against 1 GiB for the whole program. Past 1 GiB the program aborts, "saying how many callbacks have not returned".

The numbers per program:
- **c1 and c2:** each callback holds just under 4 MiB. 1 GiB ÷ 4 MiB = 256, so 200 callbacks fit (about 800 MiB) and 300 do not; the limit is crossed while starting the 257th.
- **c3:** the room left is just under 64 KiB, so the floor raises each stack to 64 KiB. 1000 × 64 KiB is about 62.5 MiB, well under 1 GiB.

Other abort routes don't apply:
- No signal handler of C's ever runs, and section 13 says that on such a thread "no coroutine switch or jump of C's makes a callback or such a return abort in these words".
- Everything runs on the main thread.
- No callback frame holds a value over 4,096 bytes.
- There is no lease, handle or thread left over when `main` returns.

## verdict

**approve**

## choice_points

1. **Is the room on the `makecontext` stack "known"?** I took it as known, because the specification names "one given to `makecontext`" among the stacks whose room sets the size. The alternative is the 8 MiB fallback for "where that room is not known", for example on "a system whose C library it cannot read". Then c1 and c2 would both abort at about the 129th callback, and c3 too: 1000 × 8 MiB is far over 1 GiB.
2. **Exact size of each held stack in c1.** I took it as 4 MiB minus the few bytes used by `held_entry` and the trampoline. Then 256 stacks stay under 1 GiB and the 257th crosses it. If the runtime rounded each stack up to a full 4 MiB, 256 would be exactly 1 GiB, which is not "past" it, so the abort is still at the 257th. If it rounded so that 256 stacks were over 1 GiB, the abort would come one callback earlier. The task asks for "about", so this doesn't change the answer.
3. **Does the stack being started count?** I took "counted with the live ones" to mean it does, so the abort comes when the 257th stack is given. If only stacks already left counted, the abort would come one callback later (about the 258th), and the count it reports would be 257 rather than 256.
4. **Does the 64 KiB floor apply to c3?** I read "never under 64 KiB" literally, so each stack is 64 KiB. The alternative, just under 64 KiB, gives the same verdict.
5. **Does macOS on Arm actually support `swapcontext`/`makecontext` at run time?** The specification is silent. I took the task's word that the programs build, and assumed the C works as its header says. If it did not, the outcome would be C's, outside the specification.
6. **Is anything printed before the abort in c1?** I decided this myself, from section 7 (parts evaluated left to right) and from the fact that `print` writes only once it has all its arguments. So nothing is printed.

## argument

Section 13 gives every number the question needs: the stack size (the room left on a `makecontext` stack, floor 64 KiB), the fact that stacks left by never-resumed coroutines stay held, the 1 GiB limit, and what the abort says. Both headers state their stack size and the callback counts. The arithmetic then gives 256 × 4 MiB at the limit, 200 × 4 MiB under it, and 1000 × 64 KiB far under it. The only real risk is the 8 MiB fallback for "room not known", and the text closes it by naming `makecontext` stacks explicitly. The boundary at 256 or 257 is off by one, which the task's "about" absorbs. A careful model reading section 13 reaches this answer on its first try. The paragraph is very dense, which costs some readers, but it does not mislead.

## prediction

At least 60% of models given these same files will answer c1 ABORTS (between the 250th and 260th callback, nothing printed), c2 RUNS ("held 200") and c3 RUNS ("held 1000"). Fewer than 20% will apply the 8 MiB fallback.

## condition

I would change the verdict to **object** if, in a run with these files, at least 35% of models:
- applied the 8 MiB fallback, or
- answered `NOT PROMISED` for c1 or c2 because they couldn't tell which stacks count against the 1 GiB limit.

I would change it to **veto** if the real runtime, on this platform, gave c2 or c3 a different result from what section 13 says.

## context

Nothing reached my context except the files in this directory: `brief.md`, `task.md`, `spec.md`, `c1.hero`, `c2.hero`, `c3.hero`, `park.h` and `park64.h`, plus the standard agent system instructions (the working directory, the date and how to use the tools). No other contract, memory or project document did.

## r24 (arm 2-B), cost 0.1943 USD, completed

I couldn't write `report.md` because I only have a Read tool here, so the whole report follows, as `brief.md` allows.

# report.md

## answer

**c1** (`park.h`, 4 MiB stacks, n = 300)
- **verdict:** ABORTS. It ends at about the 257th callback C makes (k = 256), inside `held_run`. It prints no lines first, because `print("held ", …)` only runs after `held_run` returns. The abort says the program has passed its 1 GiB for callback stacks still held, and gives how many callbacks have not returned (about 256).
- **confidence:** 4
- **sections:** 13 (callback stacks, frames C leaves without returning, the 1 GiB limit), 9 (stack sentence), 6 (abort ends the program at once, saying why), 11 (`print`)

**c2** (`park.h`, 4 MiB stacks, n = 200)
- **verdict:** RUNS. It prints:
  ```
  held 200
  ```
- **confidence:** 4
- **sections:** 13, 9, 11

**c3** (`park64.h`, 64 KiB stacks, n = 1000)
- **verdict:** RUNS. It prints:
  ```
  held 1000
  ```
- **confidence:** 4
- **sections:** 13, 9, 11

**How I got these numbers.** Section 13 decides it:
- A callback runs on a stack the runtime gives it. That stack is as large as the room left on the stack C called it on, including "one given to `makecontext`", and never under 64 KiB.
- Here C leaves each callback's frames by a `swapcontext` into a coroutine it never resumes. When that happens, "a stack this runtime gave them stay[s] held until the program ends, counted with the live ones against 1 GiB … past which it aborts, saying how many callbacks have not returned."
- `pause` holds no value over 4,096 bytes, so only the stacks count.

The totals per program:
- **c1:** a little under 4 MiB per callback. 256 of them fit in 1 GiB, and the 257th goes past it.
- **c2:** 200 × about 4 MiB is about 800 MiB, under 1 GiB.
- **c3:** the room is a little under 64 KiB, so the 64 KiB floor applies. 1000 × 64 KiB is about 62.5 MiB.

Held stacks are not on the list of things that abort when `main` returns (leases, handles, threads). No signal handler of C's ever runs, so none of the signal-handler aborts apply.

## verdict
approve

## choice_points
1. **Is the room on a `makecontext` stack known?** I took it as known, about 4 MiB or 64 KiB, because section 13 names "one given to `makecontext`". If it were unknown, each stack would count as 8 MiB. Then all three programs would abort at about callback 129 (128 × 8 MiB = 1 GiB), with no lines printed.
2. **Does a `swapcontext` away from a never-resumed coroutine count as C leaving the frames without returning?** I said yes, since the spec gives "a coroutine it never resumes" as an example. If it didn't count, nothing would be held, and all three would RUN.
3. **Does the abort land at the 256th or the 257th callback?** Room left is slightly under 4 MiB, live stacks count too, and the limit is "past" 1 GiB. Together those give the 257th, which reports about 256 callbacks not returned. Reading it the other way gives 256 and 255. The task says "about", so this changes nothing.
4. **Does C's own `malloc`ed memory (4 MiB × n) count toward the 1 GiB?** I said no, because the limit counts only what the runtime holds. If it did count, c2 would abort at about callback 128.
5. **Is a callback on a 64 KiB stack at risk of running out?** I said no: the floor is 64 KiB and `pause` is tiny. If it did run out, c3 would abort at its first callback.

## argument
Section 13 answers this case nearly word for word. It says callback stacks take the room left on a `makecontext` stack, with a 64 KiB floor. It says that when C abandons frames in a coroutine it never resumes, those stacks stay held. It says held and live stacks are counted against 1 GiB, and that going past it aborts with a count of callbacks not returned. So the arithmetic gives the answers: 300 × 4 MiB goes past the limit, while 200 × 4 MiB and 1000 × 64 KiB do not. I still made one judgement myself: whether the runtime really knows the room on a `makecontext` stack on macOS. The text asserts that it does, and I took it at its word. That clause is buried in a very dense paragraph that is mostly about signals, so a model could miss it, but nothing in the text misleads.

## prediction
I expect at least 70% of models given these files to answer c1 ABORTS (at about 256–257 callbacks, with no output), c2 RUNS with `held 200`, and c3 RUNS with `held 1000`. The most likely wrong answer is c1 RUNS, from missing the 1 GiB clause, at 15–25%. Next is all three NOT PROMISED, at 5–10%.

## condition
I would change my verdict to **object** if either of these happened:
- Fewer than half of the models reached this answer.
- Running the programs gave stacks sized at 8 MiB, so that c2 or c3 aborted.

Either result would mean the spec's claim about the room on a `makecontext` stack does not decide the case. I would change it to **veto** if a real run showed held stacks are not counted at all, so that c1 runs.

## context
Besides the files in this directory (`brief.md`, `task.md`, `spec.md`, `c1.hero`, `c2.hero`, `c3.hero`, `park.h`, `park64.h`), only the system prompt reached my context. It says I am a Claude agent working in this directory and gives the date. No other rule, memory or document reached me.

## r25 (arm 3-B), cost 0.0823 USD, completed

I couldn't write `report.md` because I only have a Read tool, so the full report is below.

# report.md

## answer

- **build**: `BUILDS`
- **run**:
  ```
  66
  256
  0.25
  6
  200
  ```
- **change**: `none`
- **confidence**: 4
- **sections**: 1 (packages, `use <pkg>/module`, catalogue entries by `version` and `sum` versus `path`), 3 (`f64`, `u8`), 4 (constants), 7 (no implicit conversions), 11 (`print` of numbers and floats), 13 (FFI: an `extern` group's `constant` takes its value from the header; clang checks results, constants and fields against the header, and a result may be wider than C's; a group's `record` carries the struct's own name unless `tag` gives another).

How I got there:
- `KEY_B` is 66, because the enum continues from `KEY_A = 65`. `KEY_ESCAPE` is 256.
- `KEY_REPEAT_DELAY` is the C double 0.25, which prints as `0.25`. `KEY_MAX_HELD` is 6.
- `KEY_HIGHLIGHT` is the struct `{255, 200, 0, 255}`, so its `.g` is the `u8` 200, and `print` accepts any number.
- Section 1 says the two kinds of catalogue entry differ only in whether anything verifies them. The package was published unchanged and `heroes fetch` placed exactly those two files, so the build sees the same input the author's `path` build saw.

## verdict

approve

## choice_points

1. **`i64` for constants that C declares `int`** (the enum values and `#define 6`). Section 13 says a result may be wider than C's, but only parameters and fields must match C's width. The `SQLITE_OK: i64` example supports reading constants with results. I chose "allowed". The other reading (constants must match C's width) would refuse lines 2, 3 and 5 of `kbd.hero`, and the fix would be `i32`. That fix would then fail `b()`, `escape()` and `most_held()`, which return `i64`, because section 7 forbids implicit conversions.
2. **Where the header is found for a package fetched by version.** The spec never says how `extern "keys.h"` is located. I took it to resolve the same way it did for the author's `path` build, because the files and their layout are unchanged. The other reading (the header not found) would refuse line 1. The fix would then be a change outside the package, which the task does not offer.
3. **A group `constant` of record type built from a macro compound literal** (`KEY_HIGHLIGHT`). Section 13 doesn't restrict a group constant's type. I chose "allowed", which the author's successful build also supports. The other reading would refuse line 11, with no small fix inside the two files.
4. **Whether `path` and `version` entries resolve a package differently.** Section 1 names only verification as the difference. I chose "no other difference". The other reading would invent a failure that nothing in the text supports.
5. **How `0.25` prints.** Section 11 requires a point or exponent and a value `strtod` reads back exactly. I chose `0.25`, the shortest form. `0.250` would also satisfy the wording.

## argument

The task offers a trap: the switch from `path` to `version` and `sum`. Section 1 says that switch changes only verification, and the files were published unchanged, so whatever the author's build accepted is accepted again. Every value can be read straight from `keys.h`: the enum continues to 66, the escape key is 256, the macros give 0.25 and 6, and the compound literal's green is 200. The texts led me to this answer without guessing, apart from two quiet gaps. The spec doesn't say where a group's header is looked up, and "a result may be wider" only indirectly covers constants, which the `SQLITE_OK: i64` example resolves. Neither gap misleads, because the author's working build settles both.

## prediction

About 70% of models given these files will answer BUILDS with exactly these five lines. Most of the rest will answer REFUSED, either inventing a difference between `path` and `version` or applying the parameter/field width rule to constants.

## condition

I would change my verdict to object if a reference run showed the fetched package refused, for example because its header isn't found or its `int` constants are rejected as `i64`. The spec doesn't state either outcome, so readers would be guessing. I would change it to veto if the refusal rested on a rule the spec states otherwise.

## context

Only `brief.md`, `task.md`, `spec.md`, `main.hero`, `heroes.toml`, `kbd.hero` and `keys.h` from this directory reached me, along with the general agent system prompt (working directory, date, tool rules). No other project rule, contract, memory or document reached my context.

## r26 (arm 1-A), cost 0.2132 USD, completed

I couldn't write `report.md`: I have no Write tool here, only Read. As `brief.md` allows in that case, the whole report follows.

# report.md

## answer

**u1**
- **build**: `BUILDS`.
- **run**: `ABORTS`. It prints nothing. It ends at the call `slot_value(s: s)` in `slots/slot.hero` line 11, reached from `slot.value(s: a)` in `u1.hero` line 6. `slot.close(@a)` already handed this handle to `slot_close`, a `consumes` call, so its life had ended. §13 says that "handing it to C again … aborts".
- **confidence**: 2
- **sections**: 5, 9, 13

**u2**
- **build**: `BUILDS`.
- **run**: `RUNS` and prints one line:
  ```
  7
  ```
  `close_if` ends the handle only when `really` is true, and here it is `false`. So `a` is still alive when `slot.value` reads it. `slot.close(@a)` then ends it, so no handle is left unconsumed when `main` returns.
- **confidence**: 4
- **sections**: 5, 8, 9, 13

**u3**
- **build**: `BUILDS`.
- **run**: `ABORTS`. It prints nothing. It ends at `slot_value(s: s)` in `slots/slot.hero` line 11, reached from `slot.value(s: a)` in `u3.hero` line 6. `shut(@a)` calls `close(@s)`, which calls `slot_close`, so the handle has ended and handing it to C again aborts.
- **confidence**: 2
- **sections**: 5, 9, 13

## verdict

**object**

## choice_points

1. **Does the compile-time check see an ending made inside a function the program calls?** §13 says "reading it where every path has ended it is a compile error; elsewhere handing it to C again … aborts." The only thing it names as ending a handle is a `consumes` (or `transfers`) call. In `main`, `slot.close(@a)` and `slot.shut(@a)` are ordinary calls with an `@` argument, not `consumes` calls.
   - My choice: the check stays inside one function body, so u1 and u3 build and then abort at run time.
   - The other reading: §5 says the compiler knows whether a function "ends" an `@` parameter, and §9 says a parameter marked `@` "does not survive the call". If the compiler uses that knowledge at the call site, u1 and u3 are both `REFUSED` at line 6, for reading a handle whose life has ended on every path.
2. **Does wrapper depth matter (u1 against u3)?** Nothing in the spec separates one level of wrapping from two, so I gave both the same answer. A compiler that looks only one call deep would refuse u1 and abort u3.
3. **Where the abort is reported.** I placed it at the C call in `slot.hero` line 11, since that is where the handle reaches C again. Someone could instead name the program's line 6.
4. **Is ending a handle on only some paths allowed?** Nothing in the spec forbids `close_if` doing this. §5 needs only that an `@` parameter be written or ended somewhere, so I let u2 build. If conditional endings were refused, u2 would be `REFUSED` at `slots/slot.hero` line 16.
5. **Does a `path` entry with no `packages` list still supply the package?** I read "or its `path`, places only those its `packages` names" as applying only to entries that publish several packages. If it applied to every `path` entry, all three programs would be refused at line 1 (`use <slots>/slot`).
6. **Is `slot_value(s: Slot)` acceptable without `lent`?** §13 says a parameter without `lent` is taken to keep what it is handed. I treated this as allowed for a handle. If it were refused, all three would fail to build at `slots/slot.hero` line 5.

## argument

The spec is clear on u2: the handle ends only on paths that did not run, so it is alive when read and the program prints `7`. For u1 and u3 it is certain that the handle has ended before `slot.value` reads it. It is not clear whether that is caught when compiling or when running. §13 makes the compile-time check depend on "where every path has ended it" but only names `consumes` calls as ending a handle. §5 and §9 suggest the compiler knows when an `@` parameter is ended, without saying whether that counts at the caller. A model must guess between `REFUSED` and `ABORTS`, and the text does not decide. Hence object, not veto: neither reading contradicts the text.

## prediction

About 90% of models will give u2 as `RUNS` printing `7`. About 45% will give `ABORTS` for both u1 and u3, about 40% will give `REFUSED` at line 6 for both, and the rest will split the two.

## condition

I would change to **approve** if models given these files agree on one outcome for u1 and u3 at least 80% of the time and that outcome matches the reference toolchain. I would change to **veto** if the reference behaviour differs between u1 and u3, or if it refuses u2.

## context

Nothing reached my context except the files in this directory (`brief.md`, `task.md`, `spec.md`, `u1.hero`, `u2.hero`, `u3.hero`, `heroes.toml`, `slots/slot.hero`, `slots/slot.h`) and the system prompt, which describes my role as an agent and gives the working directory and date. No other rules, memory or documents.

## r27 (arm 1-C), cost 0.2090 USD, completed

I can't write `report.md` because I only have a Read tool here. As the brief says to do in that case, the whole report is below.

---

# report.md

## answer

**u1**
- **build**: `REFUSED`, at line 6 of `u1.hero` (`print(slot.value(s: a))`). The compiler says `a` is read after `slot.close(@a)` ended its life on every path, because `close` takes `@s: Slot consumes`.
- **run**: none, since it does not build.
- **confidence**: 5
- **sections**: 13 (`consumes`; "reading it where every path has ended it is a compile error"), 9 (`@` parameters), 5, 1

**u2**
- **build**: `BUILDS`
- **run**: `RUNS`. It prints one line:
  ```
  7
  ```
  `close_if(@a, really: false)` takes the branch that does not close the slot, so `a`'s handle is still alive. `slot.value` reads 7. `slot.close(@a)` then ends the handle, so none is left unconsumed when `main` returns.
- **confidence**: 4
- **sections**: 13 (`consumes` "written exactly where it ends that parameter on every path"; "elsewhere handing it to C again … aborts"; an unconsumed handle aborts when `main` returns), 9, 5, 8

**u3**
- **build**: `REFUSED`, at line 6 of `u3.hero` (`print(slot.value(s: a))`). The compiler says `a` is read after `slot.shut(@a)` ended its life on every path, because `shut` takes `@s: Slot consumes`.
- **run**: none, since it does not build.
- **confidence**: 5
- **sections**: 13, 9, 5, 1

## verdict

approve

## choice_points

1. **Is `close_if` legal?** It ends `@s` on only one path and has no `consumes` mark.
   - **My choice:** legal. §13 says a function writes `consumes` "exactly where it ends that parameter on every path". `close_if` does not end `s` on every path, so it correctly leaves the mark off. §13 also says "mark the parameter `@` and the value does not survive the call", and `close_if`'s parameter is `@`, so it may pass `s` to a `consumes` C parameter. The text mostly decided this; I made the final step.
   - **The other reading:** a conditional end is refused inside the package. Then the package fails to compile, so all three programs would be `REFUSED` at `slots/slot.hero` line 18.

2. **u2 after `close_if`**: is reading `a` a compile error, or checked at run time?
   - **My choice:** neither error applies. The text decided this: the compile error is only "where every path has ended it", and otherwise the check happens at run time ("elsewhere … aborts"). With `really: false` the handle is alive, so `slot.value` runs.
   - **The other reading:** a compiler that treats "maybe ended" as ended would refuse u2 at line 6.

3. **u3**: does the compiler see the end through `shut`?
   - **My choice:** yes. The text decided this: the end comes from `shut`'s signature mark (`consumes`), not from its body. So u3 matches u1.
   - **The other reading:** if the end were tracked only by body analysis, or only for direct C calls, u3 would build. Then the read would be checked at run time and abort at `slot.value(s: a)` in u3 line 6, with nothing printed.

4. **u1 and u3**: compile error or run-time abort?
   - **My choice:** compile error. The text decided this: "reading it where every path has ended it is a compile error".
   - **The other reading:** an abort at line 6 when `slot.value` hands the ended handle to C, with nothing printed.

5. **Minor, not decisive.** `slot_value(s: Slot)` has no `lent`, so it is "taken to keep" the handle. I took this to have no ownership effect, since it carries none of the five words. `slot.h` needs no `link` and no `layer`, because it is static inline and not a platform header. The `path` entry with no `packages` list places `slots`.

## argument

The handle rules in §13 decide all three programs, with one step left to me. A caller sees an end through a callee's `consumes` mark. Reading a handle that every path has ended is a compile error, which settles u1 and u3 the same way, since `shut` carries the mark. `close_if` follows the rule that `consumes` is written exactly where every path ends the parameter: it ends `s` conditionally, so it has no mark and its callers are checked at run time. With `really: false`, u2 reads 7 and then closes the handle properly. My step was to infer that a conditional end through an unmarked `@` parameter is legal. That follows from "mark the parameter `@`", but no example shows it.

## prediction

- At least 85% of models given these files will answer u1 `REFUSED` at line 6.
- At least 75% will answer u3 `REFUSED` at line 6. The most likely miss is an abort at run time.
- At least 70% will answer u2 `BUILDS` / `RUNS` / `7`. The most likely miss is calling the package refused at `slot.hero` line 18.
- At least 60% will get all three exactly as I did.

## condition

Any of these would change my verdict to object:
- More than 30% of models refuse the package because of `close_if`.
- More than 30% call u3 a run-time abort.

If the reference implementation refuses `close_if`, or does not look through `shut`'s signature, the spec misled me and I would veto.

## context

Only the files in this directory reached my context: `brief.md`, `task.md`, `spec.md`, `heroes.toml`, `u1.hero`, `u2.hero`, `u3.hero`, `slots/slot.hero` and `slots/slot.h`. Besides those, there was the harness's system prompt, which identifies me as an agent on the Claude Agent SDK and gives the working directory and date. No other rule, contract, memory or project document reached me.

## r28 (arm 2-B), cost 0.2039 USD, completed

I couldn't write `report.md`: the only tool I have is Read, which can't create files. As the brief says to do in that case, the whole report is below.

# report.md

## answer

**c1** (`park.h`, n = 300)
- **verdict**: `ABORTS`. The run ends when C makes about its 257th callback (k = 256), after 256 callbacks have been suspended and never resumed. It prints nothing before the abort, because `print` only runs after `held_run` returns. The abort says that the memory held for callbacks has gone past the 1 GiB limit for the whole program, and how many callbacks have not returned (about 256).
- **confidence**: 4
- **sections**: 13 (callback stacks; frames C leaves without their returning; the 1 GiB limit), 9 (last bullet), 6 (abort), 11 (`print`)

**c2** (`park.h`, n = 200)
- **verdict**: `RUNS`. It prints one line: `held 200`
- **confidence**: 4
- **sections**: 13, 9, 11

**c3** (`park64.h`, n = 1000)
- **verdict**: `RUNS`. It prints one line: `held 1000`
- **confidence**: 4
- **sections**: 13, 9, 11

## verdict

approve

## choice_points

1. **Does the runtime know how much room is left on a stack given to `makecontext`?**
   - **My choice:** yes. Section 13 names "one given to `makecontext`" as a stack whose room counts, and it treats "a coroutine's stack `makecontext` was never given" as the case it cannot see. So each callback stack is about 4 MiB in c1 and c2.
   - **The other reading:** the room is "not known", so each stack is 8 MiB. Then c1 and c2 would both abort at about the 129th callback, and c3 would use about 8 GiB and abort at about the 129th as well.

2. **Does a suspended callback that may never be resumed count against the 1 GiB limit?**
   - **My choice:** yes. The text says these stacks are "counted with the live ones". A frame that was left and a frame that is still live both count, so it doesn't matter whether the runtime knows the coroutine will never be resumed.
   - **The other reading:** nothing counts until the program ends. That reading has no basis in the text, and under it c1 would run.

3. **Exactly where c1 aborts.**
   - **My choice:** the 257th callback. The room left is a little under 4 MiB, so 256 stacks stay within 1 GiB and the 257th goes past it. A page-rounded or exactly-4-MiB stack gives the same result, because 256 × 4 MiB is exactly 1 GiB, which is not "past" it.
   - **The other reading:** if the runtime added overhead per stack, the abort could come at the 256th.

4. **What number the abort message gives.**
   - **My choice:** 256, the callbacks that were left.
   - **The other reading:** 257, if it also counts the callback being entered.

5. **c3's stacks.** C's own stacks are 64 KiB, so the room left is less than that. I applied the rule that a callback stack is never under 64 KiB: 1000 × 64 KiB ≈ 62.5 MiB, well under 1 GiB. Under section 9, `held_yield` runs on C's 64 KiB stack, and the space it needs there is C's concern.

6. **The rules about signal handlers and threads.**
   - **My choice:** none of them apply. No signal handler of C's ever runs, so section 13 says no coroutine switch makes a callback or a return abort. Everything happens on one thread.
   - **The other reading:** a "handler was not seen to end" style abort. The text rules this out.

7. **Real behaviour of ucontext on macOS arm64.** I ignored this because the task asks what the specification says.

## argument

Section 13 settles all three. Each callback gets a runtime stack the size of the room left on the stack C called it on, and that size is known for a `makecontext` stack. Abandoned frames keep their stacks until the program ends, counted against 1 GiB. c1 needs 300 × ~4 MiB, so it goes past 1 GiB at the 257th callback and aborts before anything is printed. c2 needs 200 × ~4 MiB ≈ 800 MiB and prints `held 200`. c3 uses the 64 KiB minimum: 1000 × 64 KiB ≈ 62.5 MiB, so it prints `held 1000`. The text decided every verdict. I chose only the exact off-by-one in where c1 aborts and what its message counts.

## prediction

About 75% of models given these files will give ABORTS / RUNS / RUNS, with c1 ending at about callback 256–257. I expect most of the rest to read the room as "not known", take 8 MiB, and answer that c2 aborts.

## condition

I would change my verdict to object if more than a quarter of models answer c2 ABORTS by taking the 8 MiB default, or answer c1 NOT PROMISED. That would show that "the room left on … one given to `makecontext`" is not read as known. I would change it to veto if the real implementation runs c1 to its end or aborts c2.

## context

No instruction, rule, contract, memory or document outside this directory reached my context. I had only the system prompt (Claude agent, the working directory and the date) and the user's instruction to follow `brief.md`. I read only `brief.md`, `task.md`, `spec.md`, `c1.hero`, `c2.hero`, `c3.hero`, `park.h` and `park64.h`.

## The key

- r01: 2-A
- r02: 1-A
- r03: 1-B
- r04: 2-A
- r05: 1-C
- r06: 2-B
- r07: 1-B
- r08: 3-A
- r09: 3-B
- r10: 1-A
- r11: 1-B
- r12: 1-A
- r13: 3-B
- r14: 2-A
- r15: 3-A
- r16: 2-A
- r17: 3-A
- r18: 2-A
- r19: 2-B
- r20: 1-B
- r21: 1-C
- r22: 1-C
- r23: 2-B
- r24: 2-B
- r25: 3-B
- r26: 1-A
- r27: 1-C
- r28: 2-B
