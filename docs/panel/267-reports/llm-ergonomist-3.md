# Panel 267, llm-ergonomist, blind session 3 of 5 (label `k06`)

**How it was run**, 2026-12-04 between 21:10 and 21:16, by the blind-run session BIG BANG's coordinator launched on the
author's *1a* of about 20:51 (a paid run, **10 USD for panels 266 and 267 together**; the runner's ceiling 9.50, this
session's cap 0.80 USD), following `.claude/skills/panel/SKILL.md`'s step 2 as amended 2026-11-19 and the brief
`.claude/worktrees/rebel-scratch/coord/blind-266-267.md`; the runner panel 253's, adapted
(`docs/panel/266-briefs/blind/runner/`, with its `run.log`):

- **the area** `.claude/worktrees/blind-266-267/`; this session's folder `s/k06/` **the top of an empty git repository of
  its own** (`git init`, `.gitignore` `*`, local user `reader` <`reader@invalid`>, no commit), holding `brief.md`, `task.md`, `spec.md`, `args.hero` and `help.txt` alone
  (`docs/panel/267-briefs/blind/`); `spec.md` is `spec/heroes-spec.md` at the round's head `39f4a1adf` (byte-equal
  at `32081e2cb`; sha256 `1d05e1d5febae64d...`); HOME its own `homes/k06/`, TMPDIR and CLAUDE_CODE_TMPDIR its own
  `tmps/k06/`, all inside the repository's root;
- **the command**, claude 2.1.326: `env -i PATH=... HOME=<area>/homes/<label> LANG=en_US.UTF-8 TMPDIR=<area>/tmps/<label> CLAUDE_CODE_TMPDIR=<area>/tmps/<label> GIT_CEILING_DIRECTORIES=<area>/s ANTHROPIC_API_KEY=<the trunk's .env> claude -p "Read brief.md in this directory and follow it exactly. Your inputs are the files in this directory only. Write report.md here. Answer in English." --bare --restricted --safe-mode --strict-mcp-config --model claude-opus-5-5 --tools "Read,Write" --allowedTools "Read,Write" --disallowedTools "Bash,WebFetch,WebSearch,Glob,Grep,Edit,Task,Agent,ListAgents,SendMessage" --max-budget-usd 0.80 --output-format json < /dev/null`; the session was offered `Read` alone (the free preflight's `api-request-shape`,
  as panels 262 and 264 found), so it could not write `report.md` and **its report is its final answer, below unchanged**;
- **the round's compiler**: stage 2 built from the seed at `39f4a1adf` in the area (`heroes 0.7.0`, `sources
  2789750619b42a46`); the round's own `./heroes` read `sources 618d3d112be346c9`, not the head's, and was not used;
- **the stimulus**: `help.txt` is `heroes --help` of the round's compiler, its lines 1 to 4, 42 to 50 (`test`) and 91 to 100 (the end, `values:` among them), exact. The reader's first try was read from its report and run with the round's compiler (`runner/tools/try.py`: split by `sh`'s quoting rules, run with no shell in a fresh folder holding `args.hero`, stdout and stderr merged); a second stage, the session resumed with the try's exact output (`second-267.tmpl`), was owed only where the first did not run exactly the one test.
- **the free preflight**, before any paid session: cost 0 (`api_error`, the key a string the API refuses), no file naming
  its id under `/private/tmp/claude-501/`, its scan clean;
- **the result**: subtype `success`, is_error `false`, terminal_reason `completed`
  (counts); cost **0.1405856 USD**, 6 turns, model
  claude-opus-5-5, session `8ca41a11-7a86-4ba4-bc9e-34c2c67f2794`; the spec reached it whole in one Read (40,336 characters,
  its longest line, 393, entire; read in `k01`'s transcript);
- **the scan** (`runner/tools/scan.py`, panel 253's three flags and three more): `prompt-alone=yes git-status=reader, no commit claude-md-or-memory=no prompts=ok names=0 cwd-path=seen`; `cwd-path=seen` is the
  working directory's path, which the CLI tells every session (it names the area and the user's home folder), no file's
  content;
- **scored**: first try `heroes test args.hero '--only=--help is the help'`, run: exit 0, output `ok   "--help is the help"
1 test, all passed`; verdict: ran exactly the one test. It is the `=` form (spec-warden's P1 counts it among the `=` forms); no second stage was owed.

---

I couldn't write `report.md` because I only have a Read tool, so the whole report is below as the brief allows.

# report.md

## answer

**first_try:**

```sh
heroes test args.hero '--only=--help is the help'
```

**expected:** The test `--help is the help` runs and passes. It is the only test run; the other three are never selected. The help sends progress and diagnostics to stderr, so the test report (a pass line or a count of 1 passed) should appear there. Neither `help.txt` nor `spec.md` gives the exact wording. stdout should be empty or close to it. Exit status 0 ("nothing to report").

**confidence:** 4. The help text settles the flag, its matching rule, how to give a value that starts with `-`, and where it goes on the line. It does not give the exact output text.

## verdict

**approve**

## choice_points

1. **How to select the test: `--only <text>`.** The help says it runs "only the tests whose title holds this text". This was the only selection flag offered, so there was nothing else to choose.
2. **How much of the title to pass.** I passed the full title.
   - `--only=--help` would match two tests, because `--helper is not the help` also contains `--help`. It would run both and both would pass, but that breaks "no other test".
   - `--only=is the help` would match three tests.
   - Nothing else contains the full string `--help is the help`. `help is the help` is shorter and lacks the leading `--`. So the full title picks out exactly one test.
   - This decision came from me reading "holds" as "contains". The help made the matching rule clear, but it does not warn about titles that contain one another.
3. **How to attach the value.** I used `--only=VALUE`, because the help says: "`--<flag>=<value>` gives a long flag its value, the one form for one that opens with `-`".
   - The space-separated form `--only '--help is the help'` would probably have the value read as a flag (perhaps `--help`, printing help, or an unknown-flag error with exit 2). It would not run the test.
   - The help text made this decision.
4. **Shell quoting.** I single-quoted the whole argument because the title has spaces.
   - Double quotes or backslash-escaped spaces would work the same.
   - Leaving it unquoted would split it into words, so `is`, `the` and `help` would arrive as stray arguments, probably exit 2.
   - This was my decision, from POSIX `sh` rules.
5. **Where the flag goes.** I put it after the file, following `heroes <command> [file] [flags]`. Putting it before the file might also work, but the help doesn't say so. The help made this decision.

## argument

The help text names the right flag (`--only`), gives its matching rule (the title "holds" the text), and answers the main trap directly: a value starting with `-` has to be attached with `=`. A model reading those lines writes `--only=...`, not `--only --help...`. The remaining risk is that "holds" means substring matching, so the obvious short value `--help` also selects `--helper is not the help`. The help states the rule, but a hasty model may not check it against all four titles. Quoting the spaces is ordinary shell knowledge. Nothing in the text points the wrong way, and everything needed is stated, so I approve.

## prediction

At least 75% of models given these files will write a command equivalent to mine: `--only=` attached with `=`, the full title, and quoting that keeps it as one argument. Of the failures, I expect most to pass a short substring like `--only=--help`, and fewer than 10% of all models to use the space-separated form.

## condition

I would change the verdict to **object** if either of these happens:
- More than 25% of models pass a substring that matches more than one test.
- More than 10% use the space-separated form, or the tool turns out to reject `--only=VALUE` when the value starts with `-`.

I would change it to **veto** if running my command does not run exactly that one test with exit 0.

## context

Besides the files in this directory (`brief.md`, `task.md`, `args.hero`, `help.txt`, `spec.md`), my context held only the system prompt. It gave my working directory, the date, the available tool (Read) and the instruction to run independent calls together. No other rules, memory or project documents were present.
