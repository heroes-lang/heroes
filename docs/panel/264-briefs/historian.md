# Panel 264, the historian's brief

Read `00-shared.md` beside this file first, whole; it binds you. Your seat's charter: `.claude/agents/historian.md`; you
search the web and every precedent you cite is marked `verified` only after you read its page.

**The question**: how have other runtimes treated a signal handler that leaves its stack by a jump to a point saved by code
the runtime cannot see, and then runs code of the runtime's before the handler comes back? Candidates to verify, not
premises: Go's rules for signal handlers and `sigaltstack` with cgo; AddressSanitizer's fiber-switch API
(`__sanitizer_start_switch_fiber`) and what it says of a switch it is not told of; the POSIX rule on async-signal-safe
functions and `longjmp` out of a handler; glibc's and Boost.Context's documented limits for switching inside a handler;
the Boehm collector's and a sampling profiler's handlers; and, for the critic's route R-d (`00-shared.md`, repaired
2026-11-28 from 18:51), any runtime that refuses at the point a handler returns through its own wrapper once it judged
that handler left, rather than at the jump. For each: what the page states, its date, and whether the
runtime refuses, tolerates or leaves the shape undefined. Say what route (a) or (b) each precedent favours, and only what
the page itself supports.

Write `docs/panel/264-reports/historian.md` as you go.
