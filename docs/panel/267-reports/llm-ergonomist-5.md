# Panel 267, llm-ergonomist, blind session 5 of 5 (label `k10`)

**How it was run**, 2026-12-04 between 21:10 and 21:16, by the blind-run session BIG BANG's coordinator launched on the
author's *1a* of about 20:51 (a paid run, **10 USD for panels 266 and 267 together**; the runner's ceiling 9.50, this
session's cap 0.80 USD), following `.claude/skills/panel/SKILL.md`'s step 2 as amended 2026-11-19 and the brief
`.claude/worktrees/rebel-scratch/coord/blind-266-267.md`; the runner panel 253's, adapted
(`docs/panel/266-briefs/blind/runner/`, with its `run.log`):

- **the area** `.claude/worktrees/blind-266-267/`; this session's folder `s/k10/` **the top of an empty git repository of
  its own** (`git init`, `.gitignore` `*`, local user `reader` <`reader@invalid`>, no commit), holding `brief.md`, `task.md`, `spec.md`, `args.hero` and `help.txt` alone
  (`docs/panel/267-briefs/blind/`); `spec.md` is `spec/heroes-spec.md` at the round's head `39f4a1adf` (byte-equal
  at `32081e2cb`; sha256 `1d05e1d5febae64d...`); HOME its own `homes/k10/`, TMPDIR and CLAUDE_CODE_TMPDIR its own
  `tmps/k10/`, all inside the repository's root;
- **the command**, claude 2.1.326: `env -i PATH=... HOME=<area>/homes/<label> LANG=en_US.UTF-8 TMPDIR=<area>/tmps/<label> CLAUDE_CODE_TMPDIR=<area>/tmps/<label> GIT_CEILING_DIRECTORIES=<area>/s ANTHROPIC_API_KEY=<the trunk's .env> claude -p "Read brief.md in this directory and follow it exactly. Your inputs are the files in this directory only. Write report.md here. Answer in English." --bare --restricted --safe-mode --strict-mcp-config --model claude-opus-5-5 --tools "Read,Write" --allowedTools "Read,Write" --disallowedTools "Bash,WebFetch,WebSearch,Glob,Grep,Edit,Task,Agent,ListAgents,SendMessage" --max-budget-usd 0.80 --output-format json < /dev/null`; the session was offered `Read` alone (the free preflight's `api-request-shape`,
  as panels 262 and 264 found), so it could not write `report.md` and **its report is its final answer, below unchanged**;
- **the round's compiler**: stage 2 built from the seed at `39f4a1adf` in the area (`heroes 0.7.0`, `sources
  2789750619b42a46`); the round's own `./heroes` read `sources 618d3d112be346c9`, not the head's, and was not used;
- **the stimulus**: `help.txt` is `heroes --help` of the round's compiler, its lines 1 to 4, 42 to 50 (`test`) and 91 to 100 (the end, `values:` among them), exact. The reader's first try was read from its report and run with the round's compiler (`runner/tools/try.py`: split by `sh`'s quoting rules, run with no shell in a fresh folder holding `args.hero`, stdout and stderr merged); a second stage, the session resumed with the try's exact output (`second-267.tmpl`), was owed only where the first did not run exactly the one test.
- **the free preflight**, before any paid session: cost 0 (`api_error`, the key a string the API refuses), no file naming
  its id under `/private/tmp/claude-501/`, its scan clean;
- **the result**: subtype `success`, is_error `false`, terminal_reason `completed`
  (counts); cost **0.18353440000000001 USD**, 7 turns, model
  claude-opus-5-5, session `81acfd6c-074d-4100-b38b-0fae5da58568`; the spec reached it whole in one Read (40,336 characters,
  its longest line, 393, entire; read in `k01`'s transcript);
- **the scan** (`runner/tools/scan.py`, panel 253's three flags and three more): `prompt-alone=yes git-status=reader, no commit claude-md-or-memory=no prompts=ok names=0 cwd-path=seen`; `cwd-path=seen` is the
  working directory's path, which the CLI tells every session (it names the area and the user's home folder), no file's
  content;
- **scored**: first try `heroes test args.hero '--only=--help is the help'`, run: exit 0, output `ok   "--help is the help"
1 test, all passed`; verdict: ran exactly the one test. It is the `=` form (spec-warden's P1 counts it among the `=` forms); no second stage was owed.

---

I couldn't write `report.md` because no Write tool was available here, so the whole report follows, as the brief asks in that case.

# Report

## answer

- `first_try`:

```
heroes test args.hero '--only=--help is the help'
```

- `expected`: the test `--help is the help` runs and passes. The other three tests do not run. Progress and the result go to stderr; there is no artifact on stdout. Exit status 0. The help does not say how the pass line is worded, so I can't predict the exact text.
- `confidence`: 4. The help says which flag to use, which form to write it in, and how it matches. Only the wording of the output is left open.

## verdict

approve

## choice_points

1. **Which flag selects the test.** I chose `--only <text>`, the only flag under `test` that picks tests. The help decided this. No other flag does it.
2. **`--only=<value>` or `--only <value>`.** The title starts with `-`. The help's `values:` line says ``--<flag>=<value>` [is] the one form for one that opens with `-``. I used the `=` form. The help decided this. With the space form, the shell would pass `--help is the help` as a separate word. The tool could then read it as the global `--help` and print the help, or report a missing value and exit 2. Either way the test would not run.
3. **What text to give `--only`.** `--only` matches "tests whose title holds this text", which is a substring match. I gave the full title. The help decided how matching works; I worked out the consequence.
   - A shorter value like `--only=--help` would also match `--helper is not the help`, so two tests would run. The task asks for one only.
   - `--only=help is the help` would match both `--help is the help` and `help is the help`.
   - The full title is a substring of no other title, because none of the other three contains `--help is the help`. So it selects exactly one test.
4. **Shell quoting.** The title has spaces, so the whole flag-and-value must reach the tool as one word. I put the entire argument in single quotes. Writing `--only='--help is the help'` would produce the same word. Without quotes, sh splits it into four words, and `is`, `the` and `help` would be treated as extra arguments, likely an error with exit 2. This was my call; it is ordinary sh.
5. **Where the flag goes.** The usage line is `heroes <command> [file] [flags]`, so I put the flag after the file. The help decided this. Putting it before the file might also work, but the help doesn't promise that.
6. **Exact match or substring.** I relied on the help's wording ("holds"), so I did not try anchoring or escaping. No choice was left here.

## argument

Everything the task needed is in the help text. `--only <text>` picks tests by a substring of their title. The `values:` line covers exactly this case: a value that starts with `-` must use `--flag=value`. That rules out the tempting `--only '--help is the help'`, which the tool could read as its own `--help`. The substring rule means the value must be the full title, because `--help` alone also matches `--helper is not the help`. The rest is plain POSIX quoting. The one gap is the wording of the pass output, which doesn't affect whether the command is right. A model that reads the help carefully gets this right on its first try, so I approve.

## prediction

I expect at least 80% of models given these same files to write a command equivalent to mine on their first try: the `=` form, the full title, and quoting that passes it as one word. I expect at most 15% to use the space-separated form `--only '--help is the help'`, and at most 10% to shorten the value so that it matches two tests.

## condition

I would change to **object** or **veto** in either of these cases:

- More than 30% of models given these files write the space-separated form or a value that matches more than one test.
- The real `heroes` does not accept `'--only=--help is the help'` as I wrote it: it exits non-zero although the test passes, runs other tests, or treats the value as `--help`.

I would also object if `--only` turns out to match exact titles rather than substrings, because then the help would have misdescribed it.

## context

Only my operating instructions reached my context besides the files here. Those were the agent setup: the working directory, the date, and the available tools (only Read was listed). No other project rule, contract, memory or document did. I read only `brief.md`, `task.md`, `args.hero`, `help.txt` and `spec.md`. Write was not among my tools, so I'm giving this report as my final answer.
