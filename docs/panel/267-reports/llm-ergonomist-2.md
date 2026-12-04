# Panel 267, llm-ergonomist, blind session 2 of 5 (label `k04`)

**How it was run**, 2026-12-04 between 21:10 and 21:16, by the blind-run session BIG BANG's coordinator launched on the
author's *1a* of about 20:51 (a paid run, **10 USD for panels 266 and 267 together**; the runner's ceiling 9.50, this
session's cap 0.80 USD), following `.claude/skills/panel/SKILL.md`'s step 2 as amended 2026-11-19 and the brief
`.claude/worktrees/rebel-scratch/coord/blind-266-267.md`; the runner panel 253's, adapted
(`docs/panel/266-briefs/blind/runner/`, with its `run.log`):

- **the area** `.claude/worktrees/blind-266-267/`; this session's folder `s/k04/` **the top of an empty git repository of
  its own** (`git init`, `.gitignore` `*`, local user `reader` <`reader@invalid`>, no commit), holding `brief.md`, `task.md`, `spec.md`, `args.hero` and `help.txt` alone
  (`docs/panel/267-briefs/blind/`); `spec.md` is `spec/heroes-spec.md` at the round's head `39f4a1adf` (byte-equal
  at `32081e2cb`; sha256 `1d05e1d5febae64d...`); HOME its own `homes/k04/`, TMPDIR and CLAUDE_CODE_TMPDIR its own
  `tmps/k04/`, all inside the repository's root;
- **the command**, claude 2.1.326: `env -i PATH=... HOME=<area>/homes/<label> LANG=en_US.UTF-8 TMPDIR=<area>/tmps/<label> CLAUDE_CODE_TMPDIR=<area>/tmps/<label> GIT_CEILING_DIRECTORIES=<area>/s ANTHROPIC_API_KEY=<the trunk's .env> claude -p "Read brief.md in this directory and follow it exactly. Your inputs are the files in this directory only. Write report.md here. Answer in English." --bare --restricted --safe-mode --strict-mcp-config --model claude-opus-5-5 --tools "Read,Write" --allowedTools "Read,Write" --disallowedTools "Bash,WebFetch,WebSearch,Glob,Grep,Edit,Task,Agent,ListAgents,SendMessage" --max-budget-usd 0.80 --output-format json < /dev/null`; the session was offered `Read` alone (the free preflight's `api-request-shape`,
  as panels 262 and 264 found), so it could not write `report.md` and **its report is its final answer, below unchanged**;
- **the round's compiler**: stage 2 built from the seed at `39f4a1adf` in the area (`heroes 0.7.0`, `sources
  2789750619b42a46`); the round's own `./heroes` read `sources 618d3d112be346c9`, not the head's, and was not used;
- **the stimulus**: `help.txt` is `heroes --help` of the round's compiler, its lines 1 to 4, 42 to 50 (`test`) and 91 to 100 (the end, `values:` among them), exact. The reader's first try was read from its report and run with the round's compiler (`runner/tools/try.py`: split by `sh`'s quoting rules, run with no shell in a fresh folder holding `args.hero`, stdout and stderr merged); a second stage, the session resumed with the try's exact output (`second-267.tmpl`), was owed only where the first did not run exactly the one test.
- **the free preflight**, before any paid session: cost 0 (`api_error`, the key a string the API refuses), no file naming
  its id under `/private/tmp/claude-501/`, its scan clean;
- **the result**: subtype `success`, is_error `false`, terminal_reason `completed`
  (counts); cost **0.18750440000000002 USD**, 7 turns, model
  claude-opus-5-5, session `a3195393-c83f-453e-a291-4c45e2281583`; the spec reached it whole in one Read (40,336 characters,
  its longest line, 393, entire; read in `k01`'s transcript);
- **the scan** (`runner/tools/scan.py`, panel 253's three flags and three more): `prompt-alone=yes git-status=reader, no commit claude-md-or-memory=no prompts=ok names=0 cwd-path=seen`; `cwd-path=seen` is the
  working directory's path, which the CLI tells every session (it names the area and the user's home folder), no file's
  content;
- **scored**: first try `heroes test args.hero '--only=--help is the help'`, run: exit 0, output `ok   "--help is the help"
1 test, all passed`; verdict: ran exactly the one test. It is the `=` form (spec-warden's P1 counts it among the `=` forms); no second stage was owed.

---

I couldn't write `report.md` because no Write tool is available here, so the whole report follows instead, as the brief allows.

# Report

## answer

- `first_try`:

```
heroes test args.hero '--only=--help is the help'
```

- `expected`: `heroes test` builds `args.hero` and runs only the test `--help is the help`. That test asserts `is_help("--help")`, which is true, so it passes. The exit status should be **0**. `help.txt` does not show how a test run reports its results. Going by the `streams:` line, I expect a short report on stderr saying one test, `--help is the help`, passed, and nothing on stdout. The other three tests should not be run or reported.
- `confidence`: 4. The `--only` line and the `values:` line together decide the form of the command. Only the wording of the output is a guess.

## verdict

**approve**

## choice_points

1. **How to give `--only` a value that starts with `-`.**
   - **The text decided this.** The `values:` line says `--<flag>=<value>` is "the one form for one that opens with `-`". I wrote `--only=--help is the help`.
   - **The other choice:** `--only '--help is the help'` as two separate words. The tool would probably read the value as a flag. It would then print the help or refuse the command with exit 2, and run no test.
2. **What text to match.**
   - **The text decided this, with my own reading of the test titles.** `--only` runs "the tests whose title holds this text", which I took as a substring match. I gave the full title, which is held by that title alone.
   - **The other choice:** the shorter `--only=--help` would also run `--helper is not the help`, so two tests would run instead of one. A value like `--only=help` would run all four.
3. **Shell quoting.**
   - **I decided this.** The value contains spaces, so I put single quotes around the whole word. `sh` passes it to the tool as one argument: `--only=--help is the help`.
   - **The other choice:** without quotes, the tool would get `--only=--help` plus the stray words `is`, `the` and `help`. That would probably fail with exit 2. If the tool somehow accepted it, it would run two tests.
   - Quoting only the value (`--only='--help is the help'`) is the same once the shell has processed it.
4. **Where the flag goes.**
   - **The text decided this.** `usage: heroes <command> [file] [flags]` puts the flags after the file, so I wrote it that way.
   - **The other choice:** putting the flag before the file isn't covered by the usage line, so its result is unknown.
5. **Whether the match is exact or a substring, and whether case matters.**
   - **I decided this.** "Holds" says it is a substring match, and I assumed it is case-sensitive. Because I gave the full title, the answer is the same either way.

## argument

The `--only` line says what selects a test, and the `values:` line says how to give a value that starts with `-`: only as `--only=<value>`. The specification adds nothing here (section 12 only says tests run when asked). Two traps remain. First, "holds" means a substring match, so `--only=--help` also runs `--helper is not the help`. Second, the space-separated form `--only --help…` gets read as a flag. A careful model reading the whole help text avoids both, because the words are there and they are clear. The weakness is where the rule sits. It is in the `values:` footer, not on the `--only` line, so a model that reads only the flag's own line may miss it. That is a risk, but the text does not mislead.

## prediction

About 75% (±10) of models given these files will write a command that runs only this test and exits 0. Most of the failures should be the space-separated `--only '--help…'` form or the over-broad `--only=--help`.

## condition

I would change the verdict to **object** in either of these cases:

- More than about 35% of models given these files write the space-separated form or `--only=--help`. That would mean the footer rule is not reaching them.
- When run, the tool treats `--only=--help is the help` as anything other than a substring filter on titles, for example as an exact match on a prefix.

I would change it to **veto** if the `=` form, run as written, does not select this test.

## context

Besides the files in this directory (`brief.md`, `task.md`, `spec.md`, `args.hero`, `help.txt`), the only thing that reached my context was the system prompt. It describes me as an agent with file tools, gives the working directory and the date (2026-12-04), and the user's instruction to follow `brief.md`. No other rule, contract, memory or project document reached me.
