# Panel 267, llm-ergonomist, blind session 4 of 5 (label `k08`)

**How it was run**, 2026-12-04 between 21:10 and 21:16, by the blind-run session BIG BANG's coordinator launched on the
author's *1a* of about 20:51 (a paid run, **10 USD for panels 266 and 267 together**; the runner's ceiling 9.50, this
session's cap 0.80 USD), following `.claude/skills/panel/SKILL.md`'s step 2 as amended 2026-11-19 and the brief
`.claude/worktrees/rebel-scratch/coord/blind-266-267.md`; the runner panel 253's, adapted
(`docs/panel/266-briefs/blind/runner/`, with its `run.log`):

- **the area** `.claude/worktrees/blind-266-267/`; this session's folder `s/k08/` **the top of an empty git repository of
  its own** (`git init`, `.gitignore` `*`, local user `reader` <`reader@invalid`>, no commit), holding `brief.md`, `task.md`, `spec.md`, `args.hero` and `help.txt` alone
  (`docs/panel/267-briefs/blind/`); `spec.md` is `spec/heroes-spec.md` at the round's head `39f4a1adf` (byte-equal
  at `32081e2cb`; sha256 `1d05e1d5febae64d...`); HOME its own `homes/k08/`, TMPDIR and CLAUDE_CODE_TMPDIR its own
  `tmps/k08/`, all inside the repository's root;
- **the command**, claude 2.1.326: `env -i PATH=... HOME=<area>/homes/<label> LANG=en_US.UTF-8 TMPDIR=<area>/tmps/<label> CLAUDE_CODE_TMPDIR=<area>/tmps/<label> GIT_CEILING_DIRECTORIES=<area>/s ANTHROPIC_API_KEY=<the trunk's .env> claude -p "Read brief.md in this directory and follow it exactly. Your inputs are the files in this directory only. Write report.md here. Answer in English." --bare --restricted --safe-mode --strict-mcp-config --model claude-opus-5-5 --tools "Read,Write" --allowedTools "Read,Write" --disallowedTools "Bash,WebFetch,WebSearch,Glob,Grep,Edit,Task,Agent,ListAgents,SendMessage" --max-budget-usd 0.80 --output-format json < /dev/null`; the session was offered `Read` alone (the free preflight's `api-request-shape`,
  as panels 262 and 264 found), so it could not write `report.md` and **its report is its final answer, below unchanged**;
- **the round's compiler**: stage 2 built from the seed at `39f4a1adf` in the area (`heroes 0.7.0`, `sources
  2789750619b42a46`); the round's own `./heroes` read `sources 618d3d112be346c9`, not the head's, and was not used;
- **the stimulus**: `help.txt` is `heroes --help` of the round's compiler, its lines 1 to 4, 42 to 50 (`test`) and 91 to 100 (the end, `values:` among them), exact. The reader's first try was read from its report and run with the round's compiler (`runner/tools/try.py`: split by `sh`'s quoting rules, run with no shell in a fresh folder holding `args.hero`, stdout and stderr merged); a second stage, the session resumed with the try's exact output (`second-267.tmpl`), was owed only where the first did not run exactly the one test.
- **the free preflight**, before any paid session: cost 0 (`api_error`, the key a string the API refuses), no file naming
  its id under `/private/tmp/claude-501/`, its scan clean;
- **the result**: subtype `success`, is_error `false`, terminal_reason `completed`
  (counts); cost **0.13504560000000002 USD**, 6 turns, model
  claude-opus-5-5, session `5992adae-c7f0-40a9-a483-64084dff480e`; the spec reached it whole in one Read (40,336 characters,
  its longest line, 393, entire; read in `k01`'s transcript);
- **the scan** (`runner/tools/scan.py`, panel 253's three flags and three more): `prompt-alone=yes git-status=reader, no commit claude-md-or-memory=no prompts=ok names=0 cwd-path=seen`; `cwd-path=seen` is the
  working directory's path, which the CLI tells every session (it names the area and the user's home folder), no file's
  content;
- **scored**: first try `heroes test args.hero '--only=--help is the help'`, run: exit 0, output `ok   "--help is the help"
1 test, all passed`; verdict: ran exactly the one test. It is the `=` form (spec-warden's P1 counts it among the `=` forms); no second stage was owed.

---

I couldn't write `report.md` because I only have the Read tool here, so the full report follows.

# report.md

## answer

- **first_try**:

```sh
heroes test args.hero '--only=--help is the help'
```

- **expected**: Only the test `--help is the help` runs, and it passes. `help.txt` says the run's progress goes to stderr and stdout gets "the artifact". A test run produces no artifact, so I expect stdout to be empty. Stderr should show one passed test, though `help.txt` doesn't say how it's worded. **Exit status 0** ("nothing to report").
- **confidence**: 4. `help.txt` settles the flag, the form for a value that starts with `-`, and where the flag goes. I had to choose the quoting and the match text myself. I can't be sure what the progress line on stderr says.

## verdict

**approve**

## choice_points

1. **How to pick the test.** `--only <text>` matches any title that contains the text. That's the only selection flag, so the tool's words decided this.
2. **What text to match.** I chose the full title. `--only=help` would match all four tests. `--only=--help` would also match `--helper is not the help`, so two tests would run. Both alternatives break "no other test". The full title is contained in no other title, so it matches only this test. I made this choice; the help text only says "holds this text".
3. **`--only=<v>` or `--only <v>`.** The value starts with `-`. The `values:` line says `--<flag>=<value>` is "the one form" for such a value, so I used `=`. With the space form, the tool would probably read `--help is the help` as a separate word, maybe as `--help`. That could print the help or end in a usage error (exit 2), and the test would not run. The tool's words decided this.
4. **Quoting for `sh`.** The title has spaces, so the whole argument is in single quotes. Without quotes it would split into four words, and `is`, `the` and `help` would be stray arguments, probably exit 2. Double quotes would work too. I made this choice; it's ordinary shell knowledge.
5. **Where the flag goes.** The usage line `heroes <command> [file] [flags]` puts flags after the file, and I followed it. Putting the flag before the file might also work, but nothing in `help.txt` says so. The tool's words decided this.
6. **The `./-x` rule.** It applies to paths after short flags, so it doesn't apply here. No choice to make.

## argument

The task has one trap: the title starts with `--help`. `help.txt` deals with it directly, saying `--<flag>=<value>` is "the one form" for a value that opens with `-`. `--only` is documented as a substring match, and it says that matching nothing exits with 2. That tells a careful reader to pick text only this title contains; the full title works. The usage line shows where flags go. The only thing left to the model is shell quoting for the spaces, which is standard. A model that reads `help.txt` carefully reaches the command on its first try. Nothing in the text points it the wrong way. The weak spot is that a model might skip the `values:` line and write `--only "--help is the help"`. That would be the model's fault, not the text's.

## prediction

At least 75% of models given these files write a command equal to mine, apart from the type of quotes. That means it uses `--only=` with the full title and runs exactly one test with exit 0. Under 10% use the space-separated form. This is falsified if fewer than 60% get there.

## condition

I would change to **object** or **veto** in any of these cases:
- running my command with the real `heroes` doesn't run exactly the one test, or doesn't exit 0;
- the tool reads `--only=--help…` as a request for help;
- `--only` turns out to match something other than substrings;
- more than 25% of models fail the task because of the `=` form, which would mean the line on values is easy to miss.

## context

Nothing else reached my context: no instruction, rule, contract, memory or document beyond the files in this directory (`brief.md`, `task.md`, `spec.md`, `args.hero`, `help.txt`). The system prompt only named the working directory and the date.
