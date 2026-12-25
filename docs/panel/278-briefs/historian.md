# Panel 278, historian (read `00-shared.md` first, § 3 before the rest)

Your mandate is precedent, advisory, no veto. **Every claim is read on the web this sitting or it is
`unverified`**, and the page's own words are quoted: when this project's prior art was read again, 33 of 90
lines said more than the page did (`.claude/rules/records.md` § And the record says whose idea it was). Your
report is `docs/panel/278-reports/historian.md`, written as you go. You build nothing, and you name nothing of
this project's author in a query.

## Your questions (00-shared § 3)

1. **C's `long`**: Go's `C.long`, Rust's `core::ffi::c_long`, Zig's `c_long`, D's `core.stdc.config.c_long`,
   Nim's `clong`. All from memory here, so all `unverified` until you read them. Does each make the type
   different per target, and what does its documentation tell a reader about code that builds on one platform
   and not on another?
2. **A callback's pointer parameter**: how Rust, Zig, Go and Python's `ctypes` let a program's function stand
   where C declares `unsigned char *` or `const void *`. Is an untyped pointer accepted there, or must the type
   be exact? And does each let a program name the pointee's type there (Rust's `*mut u8`, `ctypes`' `POINTER(c_ubyte)`), as
   this language's handle does today (`record Bytes tag uint8_t`)?
3. **What went wrong with each.** For the languages that chose a name for C's width, a dated report of a program
   that built on one platform and was refused, or worse accepted, on another; for the ones that let an untyped
   pointer stand in a callback, a dated report of what it let through. None found is an answer, with the places
   searched.

## What you return

Your seat's structure (`.claude/agents/historian.md`), each precedent `verified` with its URL and the day or
`unverified`, one `verdict` for each question, and `search`: the queries and the places swept, so that a *not
found* says where.
