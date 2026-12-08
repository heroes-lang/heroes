# M-served-editors — `heroes lsp`, and the VS Code extension complete as its first client

**Entered 2026-12-03, at row 88, by the author's instruction**, meant as: *the
LSP server with the VS Code extension, you think it over*, and by their answer
of the same day, which kept the result before the gate
(`docs/roadmap/scheduling.md`). Scheduled, no warrant. It encloses
M-lsp-server and M-vscode-extension, each retired into it, and their pages
keep what they ruled at its date.

**Why one row and not two.** The server has one client and is tested only
through it. Of the extension's four parts two had landed before the merger,
debugging through `lldb-dap` with Heroes' formatters (M-typed-inspection,
2026-10-13) and a `.vsix` that installs by hand (v0.4.0); what is left of it,
the client, the quick fixes, formatting on save and `heroes doctor` as its
health check, is nothing without the server. Two rows would place the first
tag over a server nothing speaks to.

**Why it is kept, and before the gate.** `docs/roadmap/production-ready.md`'s
row 9, *editing it*, has no other owner. The protocol is one any editor may
speak, so the verb is not the extension's alone; which editors beside VS Code
read it is unrun here. And M-lsp-server's page said on 2026-10-14 who
it is for: the packages are written by the assistant through `heroes check
--json`, so the server serves the people who arrive with the launch.

**What it delivers.**

- **`heroes lsp`**, a verb of the one command (CLAUDE.md § 10): diagnostics on
  save, formatting through the formatter, document symbols, hover and go to
  definition; and the `certain` fixes as code actions, never the guesses
  (design.md §4.17), which is `heroes check --apply` offered one fix at a
  time.
- **The extension, complete**: the client of that verb, formatting on save,
  and `heroes doctor` as the extension's own health check.
- **No incremental frontend.** It left M-lsp-server on 2026-10-14 and became
  M-latency-ceiling's return condition. The server re-analyses the whole
  program on a change, and the number its opening takes first is that
  re-check in process, never as a new process each time: Goose reads 104 ms
  on 3,318 lines that way (M-lsp-server's page, read 2026-10-25), and what
  `heroes check compiler/main.hero` costs as a process is the newest row of
  `docs/measurements/061-the-latency-ledger.md`.

**What its opening inherits**, from the two retired pages: Goose's five
points on the server and three on the extension, each read on 2026-10-25,
among them the tests as expectation lines inside the fixtures, a sweep of
random one-character edits with a latency bound, an extension that stays
usable without the verb, and a compiler never run in a workspace the editor
does not trust, `editors/vscode/extension.js` asking no `isTrusted` on
2026-12-03 either (`grep -c`, 0).

**The opening convenes a sitting**: a verb is tool surface (CLAUDE.md § 4),
and § 10's stopping rule is asked of it first.

**Acceptance** is written at its opening, after that sitting.

**Its size**, an inference from the dates of closed rows and never a
measurement: two to four days. M-lsp-server's *~250 lines of JSON-RPC* was an
estimate of its own day and counted no code action and no definition.

**Named for the deliverable**, the editors served, VS Code first. The names
refused, `M-language-server` and `M-editor-support`, and why a new id
enclosing two, are `docs/roadmap/names.md`'s.

## Retired into M-reached-compiler, 2026-12-08

**Retired 2026-12-08 into M-reached-compiler**, at row 83, by the author's answer *3b* of that evening,
with M-online-compiler (`docs/roadmap/scheduling.md`). `heroes lsp` and the VS Code extension are that
row's half for the developer who arrives with the launch, and § 10's stopping rule is still asked of
the server first. Nothing above this line changes, and the row numbers above are those of their dates.
