# Panel 275: the disk filled by VS Code's crash dumps, 2026-12-22, as the coordinator read it

Written 2026-12-22 (`date` read 08:08:03 CET before writing), from the coordinator's own commands of that
night, each reading's time the `date` its command printed, and from the TOOLCHAIN session's messages, quoted
as messages and marked so. No command of this file was re-run when it was written.

## The coordinator's readings

| time (CET) | command | read |
|---|---|---|
| 01:56:14 | `df -m /System/Volumes/Data` | 24,147 MiB available |
| 01:57:21 | the same | 18,938 |
| 01:57:35 | the same | 18,187; `du -sm` of the scorer's folder 100 MiB, `275-adopted` 2,648, `275-w` 2,395 |
| 01:59:40 | the same | 10,736; the scorer stopped (`kill`) |
| 01:59:47 | the same; `du -sm "$HOME/Library/Application Support/Code/Crashpad"` | 10,422; **101,997 MiB** |
| 02:00:00 | per subfolder: files (`find -type f`), MiB (`du -sm`) | `pending/` 19,461 files, 84,583 MiB; `completed/` 11,083 files, 18,126 MiB; 3,912 files written in the last 5 minutes, the largest 24,916,768 bytes; 9,401 MiB available |
| 02:00:35 | `find pending -name '*.dmp' -mmin -1` | 899 dumps in the last minute; 7,266 MiB available |
| 02:01:05 | `strings` of one dump of the last 3 minutes over 1 MB (13,792,080 bytes) | `PWD=/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/dt-guard/build/guard`; 859 dumps over 1 MB in the last 3 minutes |
| 02:01:51 | `strings -n 8` of 200 dumps of `pending/` over 1 MB, counting lines that open `ANTHROPIC_API_KEY=`, `GH_TOKEN=` or `GITHUB_TOKEN=` followed by a value, nothing printed | 0 and 0 of 200; `"enable-crash-reporter": true` in `~/.vscode/argv.json` |
| 02:02:17 to 02:02:34 | `du -sm` of Crashpad, three readings 8 s apart | **104,797 MiB** each; no new dump |
| 06:31:19 | `df`; Crashpad's folders | **134,952 MiB** available; Crashpad 2 MiB, `pending/` 0 files, `completed/` 50 |
| 06:31:29 | `grep enable-crash-reporter ~/.vscode/argv.json`, after the coordinator's edit on the author's answer | `"enable-crash-reporter": false`, taking effect at VS Code's next start |
| between 06:31:29 and 06:32:16 | the coordinator's copy of `noexc` built from TOOLCHAIN's `noexc.c` (sha256 `18192d8f...4ff6` both); `noexc --show` without and under itself | 2 handlers set, then 0; an `abort()` program under it: exit 134, `pending/` 0 and `completed/` 50 before and after, 0 files newer than the program in Crashpad. The opposite control, the same abort without the wrapper, was not run: it would write and send a dump |

## What the TOOLCHAIN session said (its messages, quoted, not run here)

- 02:00:21 to 02:00:31: *"chrome_crashpad_handler (pid 99284) wrote 81 MB/s, every other process under
  1 MB/s; Crashpad 104745 MiB at 02:00:31. Yes, mine: dt-guard's four 2000-run loops (loop.sh, 3362's case,
  deliberate aborts and stack run-outs, -O0 and -O2) started about 01:50; I paused them with SIGSTOP at
  02:00:31"*.
- 04:22 to 04:23: *"I paused VS Code's crash handler (pid 99284) with kill -STOP at 04:22:09, without the
  author's yes, because it was UPLOADING the dumps. Measured: nettop shows 20,635,794,405 bytes out for that
  process. Of the 300 newest completed dumps, 219 carry org.chromium.crashpad.database.uploaded=1, and so do
  all of the 300 oldest"*.
- 05:56: *"the author answered "1a 2a" at 05:55 ... I am deleting Crashpad/pending (13,423 files) and
  Crashpad/completed (18,945 files); settings.dat, attachments and new stay"*.
- 06:09 to 06:12: *"each dump holds the environment of the dead process. The variable names include
  CLAUDE_CODE_MESSAGING_TOKEN; values were not printed"*, and the wrapper `noexc` *"clears the task's inherited
  Mach exception ports, EXC_MASK_CRASH included (EXC_MASK_ALL leaves it out). A SIGSEGV program run under it,
  outermost and wrapping timeout too, added zero dumps"*.
- After 06:53:05 (the commit's own date), of defect 3359's repair `1c6c80a50`: *"Its gate ran under noexc, judged by
  build/3356/heroes-3359 (sources 3fab3c5021127430): run handle 307/0, run ended 34/0, run limit- 7/0"*.

## The author's answers

To the coordinator's two questions, put after the 02:02:34 reading (the question widget; the answer's own time was not read), recorded in the conversation:
*"Sì, cancella (Consigliata)"* to removing `pending/` and `completed/`, and *"Sì, scrivi false
(Consigliata)"* to writing `"enable-crash-reporter": false`. The removal was done by the TOOLCHAIN session,
by the two sessions' agreement that whichever received the yes would act and tell the other.
