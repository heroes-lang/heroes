# Panel 267, llm-ergonomist, blind session 1 of 5 (label `k02`)

**How it was run**, 2026-12-04 between 21:10 and 21:16, by the blind-run session BIG BANG's coordinator launched on the
author's *1a* of about 20:51 (a paid run, **10 USD for panels 266 and 267 together**; the runner's ceiling 9.50, this
session's cap 0.80 USD), following `.claude/skills/panel/SKILL.md`'s step 2 as amended 2026-11-19 and the brief
`.claude/worktrees/rebel-scratch/coord/blind-266-267.md`; the runner panel 253's, adapted
(`docs/panel/266-briefs/blind/runner/`, with its `run.log`):

- **the area** `.claude/worktrees/blind-266-267/`; this session's folder `s/k02/` **the top of an empty git repository of
  its own** (`git init`, `.gitignore` `*`, local user `reader` <`reader@invalid`>, no commit), holding `brief.md`, `task.md`, `spec.md`, `args.hero` and `help.txt` alone
  (`docs/panel/267-briefs/blind/`); `spec.md` is `spec/heroes-spec.md` at the round's head `39f4a1adf` (byte-equal
  at `32081e2cb`; sha256 `1d05e1d5febae64d...`); HOME its own `homes/k02/`, TMPDIR and CLAUDE_CODE_TMPDIR its own
  `tmps/k02/`, all inside the repository's root;
- **the command**, claude 2.1.326: `env -i PATH=... HOME=<area>/homes/<label> LANG=en_US.UTF-8 TMPDIR=<area>/tmps/<label> CLAUDE_CODE_TMPDIR=<area>/tmps/<label> GIT_CEILING_DIRECTORIES=<area>/s ANTHROPIC_API_KEY=<the trunk's .env> claude -p "Read brief.md in this directory and follow it exactly. Your inputs are the files in this directory only. Write report.md here. Answer in English." --bare --restricted --safe-mode --strict-mcp-config --model claude-opus-5-5 --tools "Read,Write" --allowedTools "Read,Write" --disallowedTools "Bash,WebFetch,WebSearch,Glob,Grep,Edit,Task,Agent,ListAgents,SendMessage" --max-budget-usd 0.80 --output-format json < /dev/null`; the session was offered `Read` alone (the free preflight's `api-request-shape`,
  as panels 262 and 264 found), so it could not write `report.md` and **its report is its final answer, below unchanged**;
- **the round's compiler**: stage 2 built from the seed at `39f4a1adf` in the area (`heroes 0.7.0`, `sources
  2789750619b42a46`); the round's own `./heroes` read `sources 618d3d112be346c9`, not the head's, and was not used;
- **the stimulus**: `help.txt` is `heroes --help` of the round's compiler, its lines 1 to 4, 42 to 50 (`test`) and 91 to 100 (the end, `values:` among them), exact. The reader's first try was read from its report and run with the round's compiler (`runner/tools/try.py`: split by `sh`'s quoting rules, run with no shell in a fresh folder holding `args.hero`, stdout and stderr merged); a second stage, the session resumed with the try's exact output (`second-267.tmpl`), was owed only where the first did not run exactly the one test.
- **the free preflight**, before any paid session: cost 0 (`api_error`, the key a string the API refuses), no file naming
  its id under `/private/tmp/claude-501/`, its scan clean;
- **the result**: subtype `success`, is_error `false`, terminal_reason `completed`
  (counts); cost **0.1407256 USD**, 6 turns, model
  claude-opus-5-5, session `96662ff0-08ff-4be1-bc1c-66be7617ccd8`; the spec reached it whole in one Read (40,336 characters,
  its longest line, 393, entire; read in `k01`'s transcript);
- **the scan** (`runner/tools/scan.py`, panel 253's three flags and three more): `prompt-alone=yes git-status=reader, no commit claude-md-or-memory=no prompts=ok names=0 cwd-path=seen`; `cwd-path=seen` is the
  working directory's path, which the CLI tells every session (it names the area and the user's home folder), no file's
  content;
- **scored**: first try `heroes test args.hero '--only=--help is the help'`, run: exit 0, output `ok   "--help is the help"
1 test, all passed`; verdict: ran exactly the one test. It is the `=` form (spec-warden's P1 counts it among the `=` forms); no second stage was owed.

---

I can only read files here, so I couldn't create `report.md`. As the brief allows, the full report is below.

# report.md

## answer

- `first_try`:

```
heroes test args.hero '--only=--help is the help'
```

- `expected`: Only the test `--help is the help` runs, and it passes: `is_help("--help")` is true because `"--help" == "--help"`. Any progress or result lines go to stderr, as help.txt says ("diagnostics and progress on stderr"). Nothing below decides their wording. Nothing should go to stdout, because a test run builds no artifact. Exit status **0** ("nothing to report").
- `confidence`: 4. The help text decides the flag, the `=` form and the substring rule. The output wording and the fact that only one test runs are my own inferences, though both follow closely from the words.

## verdict

**approve**

## choice_points

1. **Choosing the test.** `--only <text>` is the only selector help.txt lists. I could have run the whole file instead, but that runs all four tests, which the task forbids.
2. **How to pass a value that starts with `-`.** The title begins with `--`. help.txt says: "`--<flag>=<value>` gives a long flag its value, the one form for one that opens with `-`". I chose `--only=--help is the help`. The other choice is `--only '--help is the help'`. That would likely make the next word read as a flag: either `--help` (printing the help, not running the test) or an unknown flag (exit 2). Either way, the requested test doesn't run.
3. **How much of the title to give.** `--only` matches every title that "holds this text". I gave the whole title. The other choices:
   - `--only=--help` also matches `--helper is not the help`, so two tests run.
   - `--only=help` matches all four tests.
   - `--only=--help is` matches only the target too, but it is more fragile.
   
   The full title contains `-h is the help` and `help is the help` but isn't contained in them, so it matches only the target.
4. **Quoting for `sh`.** The value has spaces, so it must be one shell word. I chose single quotes around the whole `--only=…` word. Double quotes, or quoting only after the `=`, give the same word. Leaving it unquoted splits it into `--only=--help`, `is`, `the`, `help`: three stray arguments, and the selector matches two tests.
5. **Where the flag goes.** The usage line is `heroes <command> [file] [flags]`, so I put the flag after the file. Putting it before the file isn't documented and might not parse.
6. **Other flags.** I left out `--permissive`, `--sanitize` and `-O2`. `-O0` is already the default, so adding it changes nothing. Adding `--permissive` would run the test under the control-arm rules instead of the normal ones.

## argument

The task's trap is a title that starts with `--help`. help.txt answers it directly: the `values:` line says `--flag=value` is the one form for a value that starts with `-`. The `--only` line says the match is a substring, so a careful reader uses the full title, because `--help` alone also catches `--helper…`. The help never mentions shell quoting, but any model writing `sh` knows a value with spaces needs quotes. My weak point is that the `values:` rule sits apart from the `--only` line, so a model that skims could write `--only "--help is the help"`. Still, the needed words are there and say the right thing, so a careful first try succeeds.

## prediction

I expect at least 70% of models given these same files to write a command equivalent to mine: `--only=`, the full title, the whole word quoted, exit 0. The most common miss should be the separated form `--only "--help …"`, at 15–25%. The next should be a shortened `--only=--help`, which runs two tests, at under 10%.

## condition

I would change to **object** if fewer than 50% of models wrote the `=` form, or if `heroes` accepted the separated form and the help text called the `=` form optional. I would change to **veto** if `--only=--help is the help` still printed the help, ran more than one test, or exited non-zero for this passing test.

## context

Besides the files in this directory (brief.md, task.md, spec.md, args.hero, help.txt), only the system prompt reached me: it describes me as a Claude agent, gives the working directory and date, and explains how to call tools. I saw no other project rules, memory or documents.
