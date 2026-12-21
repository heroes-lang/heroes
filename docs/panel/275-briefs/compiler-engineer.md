# Panel 275, compiler-engineer (read `00-shared.md` first)

Your ceiling is design.md §1.1, §1.7 and Part 5, reached by grep; you veto a core construct or a breach of
the ceiling. **Whether the amendment of 2026-11-22 reaches a veto on a core construct is 00-shared's Q1,
and yours to judge first**: panel 145 refused the affine handle on this seat's veto, and the amendment
names the spec-warden's vetoes, not yours (00-shared § 3). A cost you measure is reported either way. Your
copy is `.claude/worktrees/275-compiler-engineer/` and your report
`.claude/worktrees/panel-275/docs/panel/275-reports/compiler-engineer.md` (00-shared § 6: the copy, the
three stages, the shared machine, no paid run, no credential).

## What you build: one walk that follows copies, and three places it may refuse

Routes E-scope, E-live and K of 00-shared § 4 differ in where they refuse, not in what they must know.
Build in your copy, on the walk that exists (`compiler/check/moved.hero` and the five modules beside it,
00-shared § 2), the knowledge that a place was bound from a handle place; then the three refusals as
modes of it, in this order, each under a provisional code, and say which you built:

- **E-scope**: the ending call, where a copy made before it is still bound;
- **E-live**: the ending call, where some path after it reads the copy;
- **K**: the copy's read or end after the end, on every path, as today's `handle_used_after_end`.

1. **Say first what the walk must follow to be sound inside one function**: a second name, a field or an
   element bound from the handle, a record or an array built holding it, a loop's binding over handles, a
   `T?` holding one, a value sent to a mailbox. Enumerate the copying constructs from the checker and the
   lowering, not from this list (00-shared's Q4): `compiler/check/lock_copies.hero`, lines 5 to 13, is an
   enumeration that already stands for a kind never copied. Say which the prototype reaches and which not.
2. **Then the calls.** A handle handed by value to a function of the program may come back inside its
   result, or be stored through an `@` parameter. The prototype may read a callee's SIGNATURE and never its
   body (`moved.hero`, lines 28 to 35, says why a summary was refused, and panel 271's R1 is the precedent
   for the signature carrying the fact). Say what the signature rule is, how many correct calls it refuses
   that a body-reading rule would accept, and whether each mode is sound without it.
3. **Two names for one counted object** (00-shared's Q3):
   `tests/golden/run/handle-reference-joins-the-life-it-finds.hero` and
   `handle-two-references-at-two-consuming-positions.hero`, where `b = ob_get(o: a)` is a `retains` result
   and both names are released. They are correct and pinned at exit 0: each mode must accept them, or you
   say why it cannot. The one-name case, `dead-handle-two-releases-through-one-name-with-retains.hero`,
   holds no copy and must not move.
4. **Must and may.** The walk is a MUST analysis today (dead only where the end lies on every path). A
   copy reachable on SOME path is a may question. Say which each mode asks, what the other would refuse,
   and for K how much of the class a must-alias leaves open: an element at an index the checker cannot
   name, a copy made in a callee, a copy on one branch.
5. **The census** (00-shared § 5, its blind set counted), trunk's stage 3 against each mode, over every
   tracked `.hero`: each file whose verdict moved, by root, and for each correct program refused the line
   and the shape. The four cases of 00-shared § 2's table and the critic's `==` shape are the ones that
   must be refused; the ten goldens of its next paragraph are expected to stop compiling: say which did,
   under which mode.
6. **Its size**, code lines in `layout`'s unit per mode, and where each module stands against its ceiling
   (`.claude/rules/module-shape.md`).

If the time a seat has gives one mode only, build E-scope, write its census, and give the other two as
what the same walk would need, in lines.

## What you judge without building it

- **Route A**, the builder's (`build-affine.md` builds its census; do not build it twice). Yours is the
  ceiling: is a type whose values are never copied a core construct by §1.7, now that one has landed as a
  checker module with no lowering change and no word (`lock_copies.hero`, panel 215)? What A adds to that
  module: a move, a lend that is not stored or returned, generics, the built-ins that copy an element,
  `for`, `T?`, maps. Cite the files a full A would touch and their line counts.
- **Q0**: whether the route reaches `(thread T)` and `(mailbox T)`, which `moved_calls.hero` (lines 30 to
  57, the critic's reading) already ends at `wait`.
- **Route C**, the copies counted at run time, and **route W**, the window removed: where the count and
  the set live (`runtime/parts/alloc.c`, at and around line 1126), what every copy and every scope's end
  of a handle would emit under C, what the set's memory becomes under W, and whether a copy inside a group
  record's field can be counted at all.
- **Q6**, the diagnostic: where it points, the class, the code, what it carries, and whether a `certain`
  fix exists.

## Your verdict

Per route A, E-scope, E-live, K, C, W and D, in the panel's shape (00-shared § 6's last two bullets), with
a prediction of the census a full landing would read and of its size.
