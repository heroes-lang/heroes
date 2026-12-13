# The Windows machine — a real one, reachable in seconds

**The box of 2026-08-31 is dead and a second one replaces it (2026-09-21).**
The provider's hour ran out, the VPS went with it, and everything below that
describes a VALUE rather than a shape was describing a machine that no longer
exists. What that cost is the reason § Rebuilding the box now exists: the first
box was provisioned by hand and **nothing wrote down how**, while the Linux
machine next door has been a `Dockerfile` anybody can re-run since the day it
was needed. The Windows equivalent is
`docs/platforms/windows/provision.ps1`.

**It has been run, on the second box, the same day** — every step but one, and
that one is the entry below on where the MSVC toolset lands. What the run found
is in the file, beside the line each finding corrects. The second box was
building the compiler from the seed **within the hour**, and the numbers in
§ What is installed and § The one line that builds the compiler here are its
own.

**There is a real Windows box for this project, and it is not the CI.** Until
2026-08-31 every Windows fact in this repository was learned through a seven-minute
GitHub Actions run, one question per round. This machine answers the same question
in seconds, so a bisection that took an afternoon takes a coffee.

**What it is and what it is not.** It is the **hunting instrument**: it finds where
something dies, it prices a hypothesis, it lets a fix be tried before it is
committed. It is **not the judge**. M-argv-execution's acceptance criterion is
*the Windows leg of CI is green* (`ROADMAP.md` § The chain, row 27), and that
stays true — a green run on this box is evidence, not the criterion. The tag goes
on when CI says so.

## It is billed by the hour, so it may be off

The machine is an [appOnFly](https://apponfly.com) Windows VPS and **the author
pays for the hours it is awake**. **It is off between sessions — that is the
resting state, not an accident** (author instruction 2026-08-31, given while
turning it off after the milestone closed). A session that needs it **turns it
on itself** with the one command of § Turning it on, below; who may and what
binds them is `.claude/rules/platforms.md` § The Windows box. Until 2026-11-20
every session that needed it started by asking the author to power it on, in so
many words, and did the machine-free parts of the work while waiting.

- **The symptom of "off"** is an SSH connect timeout, or the Tailscale row reading
  `offline` instead of `idle`. It is not an authentication error — a key failure
  means something else broke.
- **Until 2026-11-20 nobody but the author could turn it on**: it was powered
  from the appOnFly web console alone, so the assistant's move was to ask the
  author to start it. `power-on.py` now presses the console's buttons over the
  portal's own API (§ Turning it on). Still: do not wait on it in a loop, and do
  not treat it as always-available infrastructure; start it when the work needs
  it.
- **Shut nothing down on the author's behalf** unless asked, and do not assume a
  session survives: treat every visit as arriving on a machine that may have been
  rebooted since the last one. Everything below is re-checkable in one command.

## Turning it on

Written 2026-11-20, the day the program first ran and the author's instruction
let a session use it. One command from the Mac, the Python standard library
alone, and since 2026-12-05 a headless Google Chrome for Connect's second
half (below):

```sh
python3 -I docs/platforms/windows/power-on.py             # start, arm the timer, wait for ssh win
python3 -I docs/platforms/windows/power-on.py --hours 8   # ... at least 8 h before the auto shutdown
python3 -I docs/platforms/windows/power-on.py --dry-run   # sign in and read the state, change nothing
```

It exits 0 once `ssh win` answers. On a box already Running it starts nothing,
lengthens the timer where it would end sooner than asked and never shortens
it, presses Connect and waits for SSH, so it is also the command to run when
the portal reads Running and `ssh win` does not answer (below).

**The credentials** are the appOnFly account's: `APPONFLY_EMAIL` in the
environment or in the repository's `.env`, and the password in the login
keychain item `apponfly-portal` (preferred, since it keeps the secret off disk)
or in `APPONFLY_PASSWORD`. `.env.example` carries both names. The program
prints neither value. A different appOnFly account means changing only these:
the subscription, the machine and the timer are found at run time.

**What it does**, each call read from the portal's web bundle and run against
the live account on 2026-11-20; the program's docstring has the detail:

1. signs in at Firebase's password endpoint, which this project does not guard
   with reCAPTCHA (a wrong password reads `INVALID_PASSWORD`, measured);
2. finds the subscription with a Firestore query over
   `customers/<uid>/subscriptions`, passing over a canceled one, and reads the
   machine's state from the document `virtualMachines/<vmId>`;
3. calls `subscription-start` on a Stopped machine and polls until Running;
4. **arms the auto shutdown** by writing `autoShutdownTime` in
   `customers/<uid>/shutdowns/<subscription>`. The portal's web page writes that
   field when it sees Running (read in the bundle); whether the server also
   arms it on a start is unrun, so a start with no page open could leave the
   box billing with no timer. A real run always makes sure one is armed;
5. **presses Connect**, `subscription-select`, which answers
   `actionTaken: "connect"`. The author observed on the portal that the box is
   not truly up until Connect is pressed. Whether SSH alone needs it is unrun,
   since no run has left it out; `--no-connect` exists for that experiment;
   **since 2026-12-05 Connect is both halves** (below): the POST, then the
   portal's remote desktop opened in a headless Google Chrome and held open;
6. waits for `ssh win`, and past its time says what Tailscale reads of the box.

**2026-12-05, the author's words** (meant as: *when you press Connect it
sends you to "connecting", and there it initialises the machine, so you have
to stay there a while*). The POST alone did not bring the box up: two runs
that afternoon pressed it at 17:09 and 17:19 and `ssh win` stayed silent ten
minutes each, Tailscale reading the box offline, no handshake ever made. The
portal's page, read in its bundle, stores the POST's `key` in a cookie
`X-Subscription` for `.apponfly.com` and, once the machine reads Running,
sends a second tab to `https://htmlgw3-subs.apponfly.com/rdp`, an Apache
Guacamole page that logs on to the machine's desktop. The program now does
the same in a headless Chrome driven over the DevTools protocol on a pipe,
its cookie in an off-the-record context, its profile a scratch folder removed
at the end, and closes the session once `ssh win` answers. Measured that day
on a box booted 26 minutes before and still silent: the desktop drawn 11 s
after the navigation, `ssh win` answering at 19 s, and still answering once the
session closed. The program's docstring has the detail; `--no-gateway` presses
the POST alone, and a box that already answers is not connected again.

**No key is kept in the repository.** Before the first step the program reads
the portal's Firebase web key, its Firebase project and its API's address from
the `REACT_APP_` block of the portal's own JavaScript, which the page ships to
every visitor. The first version wrote the key into the program, and on
2026-11-22 GitHub's secret scanning flagged it: the key is appOnFly's and
public by design, so nothing was rotated, but a literal goes stale when
appOnFly rotates it and alarms on every copy of the tree.

**The first run, 2026-11-20**, from Stopped: the start was accepted at
14:44:45, the machine read Starting at 14:44:52 and Running at 14:45:06, the
timer was armed to 5 h 59 m, Connect answered `connect`, and `ssh win`
answered at 14:45:33, 48 s after the start request. **Earlier the same day the
portal read Running, 3 h 35 m on its timer, while Tailscale read the box
offline, last seen 7 h before, and `ssh win` timed out**: a Running the box did
not live up to. That is the case the author meets by pressing Connect, and the
program presses it too.

**2026-11-27, the author's instruction** (meant as: *you could have pressed
Connect yourself*). The box read Running from 15:37 and again from a start out
of Stopped at 20:52, and `ssh win` timed out for hours both times, Tailscale
reading the box offline and later active; the coordinator waited, asked the
author to look at the console, and lanes worked without the box. At about 23:50
the author pressed Connect on the portal and the box answered. So **when the box
reads Running and `ssh win` does not answer within a few minutes, the session
presses Connect itself**, by running this program again (each real run presses
it), and then, before concluding the box is down, **reads `tailscale status` on
this Mac**: at 23:52 the same evening it read *Tailscale is stopped* here, and
`ssh win` failed to resolve the box's name for that reason alone.

**2026-12-11, the unattended mode set on the box** (task 3159). The box's
Tailscale, 1.104.7, its service starting automatically, had been brought up
with `up --unattended`, and `tailscale debug prefs` there printed no
`ForceDaemon` on 2026-12-05 and again at 16:56 that day, the preference
`--unattended` sets; on 2026-12-05 the box had stayed off the tailnet after a
start until a desktop logged on (`power-on.py`'s step 6), and whether the
missing preference was the cause is the question the start below asks.
`tailscale set --unattended`, which sets that one preference where `up` asks
every flag again, ran over SSH at 17:14:37 and exited 0; the preferences then
differed by the one line `"ForceDaemon": true`, `ssh win` answered at
17:14:43, and this Mac read the box Online and Active. `provision.ps1` and the
manual half below set it and read it back. **Whether a start with no desktop
session now joins the tailnet is unrun** until the box's next start:
`power-on.py --no-connect` is that experiment.

**2026-12-11, the start with no desktop session** (task 3159), each time read
by `date` on this Mac. The box's own timer stopped it: `ssh win` answered at
22:03:54 and not at 22:04:32, and the portal read Stopped at 22:04:45.
`power-on.py --no-connect` asked the start at 22:05:04, read Running at
22:05:36 and `ssh win` answering at 22:05:38, having pressed no Connect and
opened no remote desktop. On the box, by its own clock at 22:05:55, Windows had
booted at 22:05:20; `query user` answered *No User exists for \**, no
`explorer` ran, and `tailscale debug prefs` read `"ForceDaemon": true`. This
Mac's Tailscale read the box active and direct at 22:06:04. **So with the
unattended mode set, a start joins the tailnet with no desktop session**. That
rests on one start, and the 2026-12-05 starts that stayed off the tailnet were
made without the preference. `power-on.py` still presses Connect unless told
`--no-connect`, and its default is left as it was.

## Rebuilding the box

Written 2026-09-21, the day the first one died. The work splits in two at one
line: **until the Mac's key opens an SSH session, only the author can act;
after it, everything is a command from the Mac.** So the manual half is kept
as short as that line allows, and the automatic half is written out in full
rather than described.

### The manual half — seven things only the author can do

1. **Create the VPS** in the provider's console and note the administrator
   password. Windows Server 2025 is what the first box ran and what
   `provision.ps1` expects; a different Windows works, and the script's version
   banner is what says which one it met.
2. **Delete the dead node** in the Tailscale admin console, before the new
   machine joins. The name is what the SSH alias resolves, and the console will
   not hand out a name it still holds.
3. **Turn RDP on, from the provider's own web console.** A fresh appOnFly VPS
   does not accept a remote desktop until it is enabled there, in the console's
   **Connect** interface — so this is the step that has to happen before there
   is any way in at all, and it is the one step in this list that no script
   could ever take over: it is performed on the provider's side of the machine
   rather than inside it. Everything below assumes it is done.

   **Two settings on that panel, and both are the tailnet rather than the
   provider** (author instruction, 2026-09-21, having just used them):

   - **`RDP access allowed from IP address` is the MAC's TAILNET ADDRESS**, the
     `100.x` this Mac carries, not a public one. The panel is asking who may
     knock, and the answer is one machine on a private network.
   - **Connect to the machine's own tailnet address on the DEFAULT port**, not
     to the `rdp.apponfly.com:<five digits>` the panel offers. The provider's
     host and port are a gateway that can change with the machine; the tailnet
     address and 3389 are the machine itself. Measured on 2026-09-21: RDP over
     the tailnet works, the same day the provider's route did not.

   The panel also carries **`Auto shutdown after`**, set to 4h 0m, which is
   the hourly billing expressing itself as a timer. It is why § It is billed by
   the hour says the resting state is off: the machine turns itself off even
   when nobody remembers to.
4. **Open the desktop session** and start **PowerShell as administrator**.
5. **Open the door, by hand, with the block below.** It is the smallest thing
   that has to be typed on a machine nothing can reach yet: an SSH server, the
   Mac's key in the file an administrator's key is actually read from, and the
   tailnet. Everything else arrives over the door it opens.

   ```powershell
   # the server
   if (-not (Get-Service sshd -ErrorAction SilentlyContinue)) {
       Add-WindowsCapability -Online -Name OpenSSH.Server~~~~0.0.1.0
   }
   Set-Service sshd -StartupType Automatic; Start-Service sshd
   New-NetFirewallRule -Name heroes-sshd -DisplayName 'OpenSSH Server (sshd)' `
       -Enabled True -Direction Inbound -Protocol TCP -Action Allow -LocalPort 22

   # the key --- one line, from `cat ~/.ssh/id_ed25519.pub` on the Mac
   $k = Read-Host 'the Mac public key'
   $f = "$env:ProgramData\ssh\administrators_authorized_keys"
   [IO.File]::WriteAllText($f, $k.Trim() + "`n", (New-Object Text.UTF8Encoding $false))
   icacls $f /inheritance:r /grant 'Administrators:F' /grant 'SYSTEM:F'

   # the tailnet. The id is CASE SENSITIVE under --exact: see below.
   winget install --id Tailscale.Tailscale --exact --silent `
       --accept-source-agreements --accept-package-agreements
   & 'C:\Program Files\Tailscale\tailscale.exe' up --hostname apponfly-vps --unattended
   # the unattended mode, set again and read back (task 3159, 2026-12-11):
   # it must print "ForceDaemon": true
   & 'C:\Program Files\Tailscale\tailscale.exe' set --unattended
   & 'C:\Program Files\Tailscale\tailscale.exe' debug prefs | Select-String ForceDaemon
   ```

   **`--exact` matches the id case sensitively**, learned here on 2026-09-21
   when this block said `tailscale.tailscale` and winget answered *No package
   found matching input criteria* — then `tailscale.exe` was not found either,
   which is the second error reporting the first. Confirmed against
   `microsoft/winget-pkgs`: `manifests/t/Tailscale/Tailscale` is a directory
   and the same path in lowercase is a 404. If winget refuses it anyway, the
   installer is a download:

   ```powershell
   Invoke-WebRequest https://pkgs.tailscale.com/stable/tailscale-setup-latest-amd64.msi `
       -OutFile "$env:TEMP\tailscale.msi"
   Start-Process msiexec.exe -ArgumentList '/i', "$env:TEMP\tailscale.msi", '/quiet', '/norestart' -Wait
   ```

   Three details are not decoration. The file is `administrators_authorized_keys`
   and not `~/.ssh/authorized_keys`, because the stock `sshd_config` carries a
   `Match Group administrators` block that reads the first and ignores the
   second. It is written **without a byte-order mark**, which is why it goes
   through `[IO.File]::WriteAllText` and not `Set-Content`: a BOM makes sshd read
   the first key as rubbish and the failure looks like a rejected key. And
   `icacls` is not hardening — sshd's `StrictModes` refuses the file outright if
   anyone but SYSTEM and the administrators can write it.

6. **Say the word.** The assistant copies `provision.ps1` over with `scp` and
   checks the door works. Then one line in the desktop session finishes the
   machine:
   ```powershell
   powershell -ExecutionPolicy Bypass -File C:\w\provision.ps1
   ```
   **It is run from the desktop and not over SSH on purpose**: the Build Tools
   installer is the long step, and Windows sshd kills every process of a session
   when the session closes (§ Two lessons about sessions). A console nobody is
   holding open is the safer place for it.

   Once the repository is pushed, this step can fetch the script itself and the
   block above is left with nothing to do but the door:
   ```powershell
   mkdir C:\w -Force; irm https://raw.githubusercontent.com/heroes-lang/heroes/main/docs/platforms/windows/provision.ps1 -OutFile C:\w\provision.ps1
   ```

7. **Read back the two lines the script ends with**, the tailnet name and the
   tailnet addresses. Nothing else is owed by hand.

The script is re-runnable: every step looks at the world before changing it, so
a run cut short by a reboot is finished by running it again. What it installs
and why each line is load-bearing is in the file itself, and every reason in it
is a fact this document paid for once already.

### The automatic half — the Mac, once SSH answers

```sh
# 1. the alias. HostName is the tailnet NAME, so the next box inherits it.
#    ~/.ssh/config:  Host win apponfly / HostName apponfly-vps / User Administrator
#                    IdentityFile ~/.ssh/id_ed25519 / IdentitiesOnly yes
#                    StrictHostKeyChecking accept-new
ssh win 'uname -a; git --version; clang --version | head -1'

# 2. the toolchain, asked rather than assumed
ssh win 'ls -d "/c/Program Files/Microsoft Visual Studio/2022/BuildTools/VC/Tools/MSVC/"*/'
ssh win 'echo $PATH | tr : "\n" | grep -i llvm'

# 3. the code. The bare repository is cloned from GitHub by the script, so this
#    push carries only what the Mac has and GitHub does not.
git push win main:main
ssh win 'cd /c/w/heroes && git fetch -q origin && git reset --hard -q origin/main && git log --oneline -1'

# 4. the compiler, by seed/README.md's own Windows line
ssh win 'cd /c/w/heroes && time clang -I runtime seed/heroes.c runtime/runtime.c -Wl,/STACK:67108864 -o heroes.exe && ./heroes.exe --version'

# 5. the two checks that decide whether the box is a faithful instrument
ssh win 'cd /c/w/heroes && ./heroes.exe test compiler/main.hero'
ssh win 'cd /c/w/heroes && ./heroes.exe run tests/harness/main.hero -- ./heroes.exe'
```

**Step 5's second line is the slow one** — roughly twelve minutes cold on the
first box — and Windows sshd kills every process of a session when the session
closes, so it is started from a session that stays connected (§ Two lessons
about sessions). An uncommitted file still goes by `scp` with a `C:/` path, for
the reason § How the code gets there gives.

**What this half is NOT allowed to conclude.** A green net here is evidence and
the CI leg is the judge, which was true of the first box and is true of this
one. And a timing taken here is not comparable to a timing taken on the Mac.

## How to reach it

Measured 2026-08-31, from the author's Mac.

**This table gives the shape and not the values, since 2026-09-08**
(M-open-repository): it named the machine's tailnet address, its login user, the
path of the key that opens it and the exact OS build, which together are a
targeting profile for a box whose whole defence is that it sits behind a private
network. None of it was ever a credential and the address was never routable
from the internet, so nothing here was leaked; it is removed because publishing
it buys a reader nothing and costs the machine its obscurity. **The author's own
`~/.ssh/config` holds every value**, which is where they belong and where the
alias below already sends you.

| | |
|---|---|
| Reached over | a private tailnet, by the SSH alias below |
| SSH alias | `win` (and a second one naming the provider), in `~/.ssh/config` on the Mac |
| User | the box's administrator account |
| Key | an ed25519 key on the Mac, no passphrase in the loop |
| OS | Windows Server 2025 |
| Machine | **2 logical CPUs, 2.1 GB RAM, 85.6 GB free** — the box of 2026-08-31 |
| Machine, the second box | **2 logical CPUs, 3.3 GB RAM, 76 GB free**, measured 2026-09-21 |

**`HostName` is the tailnet NAME and not the tailnet address, since 2026-09-21.**
It was the address, and the address is the one property of the machine that
does not survive the machine: when the first box died the alias `win` pointed
at `100.88.88.100` and nothing on this Mac could be told the truth without a
hand edit. MagicDNS is enabled tailnet-wide, so the name resolves, and a
replacement that joins under the same hostname inherits the alias with no edit
at all. That is why § Rebuilding the box asks, before anything else, to **delete the
dead node in the Tailscale admin console**: a second machine asking for a name
the console still holds is given `<name>-1` instead, silently, and the alias
then points at nothing.

The size matters and is stated rather than discovered: this is a small box. One
seed build and one module through one stage is what it is good at. The whole net
(1191 checks, each compiling and linking C) will be slow here, and a timing taken
on it is **not** comparable to a timing taken on the Mac.

**The default SSH shell is Git Bash**, set deliberately:

```
HKLM\SOFTWARE\OpenSSH  DefaultShell              = C:\Program Files\Git\bin\bash.exe
HKLM\SOFTWARE\OpenSSH  DefaultShellCommandOption = -c
```

So `ssh win '<any bash>'` works directly — no `cmd`, no PowerShell, no
`"C:\Program Files\Git\bin\bash.exe" -lc` wrapper. That was not cosmetic: under
`cmd.exe` git-over-SSH fails, because git wraps the repository path in single
quotes and `cmd` does not strip them (`fatal: ''C:/w/heroes.git'' does not appear
to be a git repository`, measured). Deleting those two registry values reverts it.

**The two values take effect on the NEXT connection, with no service restart**,
measured on the second box 2026-09-21. They were written from an SSH session
landing in `cmd`, and the very next `ssh win 'echo A; echo B'` printed two lines
where `cmd` had echoed the whole string back; `uname -s` then said
`MINGW64_NT-10.0-26100`. sshd reads them when it spawns a session. So
`provision.ps1` does **not** restart sshd: the restart bought nothing and would
cost that script its own session on the day it is run over SSH, which is now
the normal way to run it.

**And that makes the order of the rebuild what it is.** Git is installed first,
through `cmd`, because Git is what brings `bash`; then these two values go in;
and from the next connection onward the Mac has a real shell on the box and
everything else is ordinary scripting. Author's suggestion, 2026-09-21, and it
is what turned the second rebuild from a desktop exercise into an SSH one.

For anything longer than one line, **pipe a script over stdin** —
`ssh win 'bash -s' < script.sh`. Escaping `$?` through two shells is how a probe
comes back reporting `clang_exit=$?` instead of a number, which happened here
before the script channel replaced it.

Two nuisances to expect in output, both harmless: OpenSSH prints a
`post-quantum key exchange` warning on every connection, and `tasklist` filters
need `//FI` rather than `/FI` under MSYS.

## How the code gets there: pushed from the Mac, no credentials on the box

**No GitHub credential lives on this machine, and that is on purpose.** It is a
rented VPS; a private key copied onto it is not revocable without rotating it
everywhere it is used. The code arrives over Tailscale from the Mac, which already
holds the only key involved:

```
# on the Mac, from the repository
git push win:/c/w/heroes.git main:main         # 80.36 MiB on the first push
# on Windows
git clone /c/w/heroes.git /c/w/heroes
```

`/c/w/heroes.git` is a bare repository created with `git init --bare`. Later
pushes are incremental. **An uncommitted fix is `scp`-ed as a file** — which is
the normal case while hunting, since what is being tested is usually not committed
yet:

```
scp compiler/cli/flags.hero win:C:/w/heroes/compiler/cli/flags.hero
```

**That destination said `win:/c/w/heroes/…` until 2026-09-06 and it does not
work**, measured that day while shipping a runtime change: every file comes back
`scp: dest open "/c/w/heroes/…": No such file or directory`, and the same path in
the same session is fine over plain `ssh`. The reason is that the two go through
different servers. `ssh win '<bash>'` lands in Git Bash, where `/c/…` is MSYS's
own spelling of the drive; `scp` speaks to the **SFTP subsystem**, which is
Windows' and knows only Windows paths. So the one place in this document where a
path is not typed into bash is the one place it must be spelled `C:/`. The tell
is that the failure is a *destination* error and not an authentication one — and
`git status` on the box right afterwards is what says whether the file arrived.

**A deploy key was tried first and GitHub refused it**: `HTTP 422 — Deploy keys
are disabled for this repository`, an organisation policy on `heroes-lang`.
Read-only deploy keys are the better answer *if* that policy is changed in the
GitHub settings; until then, pushing from the Mac is both available and the
smaller blast radius, so nothing is owed here.

`gh` is installed but **not authenticated**, deliberately: reading CI runs is done
from the Mac, where the author's credentials already are. The hunt needs to read
code on Windows, not to act as the author from Windows.

**The repository being public since 2026-09-08, the box can also fetch from
GitHub with no credential**, and on 2026-10-16 that is how the history
rewritten the day before arrived. `/c/w` held nothing that day (emptied
2026-10-14 at 14:55 by the box's clock). A bare repository made with
`git init --bare --initial-branch=main`, so that a clone of it checks out
`main`, took the first push of `main` and the 69 tags from the Mac, and that
push sat ten minutes at 0% CPU on both ends with nothing received, while
one-line `ssh win` commands answered; why was not measured. Then
`git -C /c/w/heroes.git fetch https://github.com/heroes-lang/heroes.git
refs/heads/main:refs/heads/main "refs/tags/*:refs/tags/*"`, run in a session
kept open (§ Two lessons about sessions), took 23 s for 126 MB, its 70 refs the
Mac's by `diff`; the clone and the seed's build read `heroes 0.4.0` in 20 s,
and `git push win main:main` answered *Everything up-to-date*. So a whole
history comes from GitHub, and the push from the Mac stays the route for a
commit GitHub does not hold yet.

## What is installed

Measured 2026-08-31, all via `winget`:

| Tool | Version | Note |
|---|---|---|
| Git for Windows | 2.55.0.windows.3 | brings `bash`, `git`, `ssh`, `curl`, `scp` |
| LLVM / clang | 22.1.8 | **target `x86_64-pc-windows-msvc`** |
| GitHub CLI | 2.98.0 | present, not logged in |
| Windows SDK | 10.0.26100.0 | `Program Files (x86)\Windows Kits\10` |
| MSVC toolset | 14.44.35207 | confirmed 2026-08-31: `clang t.c -o t.exe` links and the binary runs |

**The second box, measured 2026-09-21**, all four through `winget` from
`provision.ps1`. Windows is 10.0.26100 on both.

| Tool | Version | Note |
|---|---|---|
| Git for Windows | 2.55.0.windows.3 | the same version, by coincidence rather than by a pin |
| LLVM / clang | **23.1.1** | a MAJOR version above the first box; target `x86_64-pc-windows-msvc`, unchanged |
| GitHub CLI | 2.101.0 | present, not logged in |
| Windows SDK | 10.0.26100.0 | arrived with the VC tools workload |
| MSVC toolset | 14.44.35207 | **under `C:\Program Files (x86)\…`, see below**; `clang t.c -o t.exe` links and the binary prints `ok` |
| Tailscale | 1.102.4 | |

**clang 23 is the reason the pinned ASan path had to go.** § What `~/.bashrc`
adds carried `/c/Program Files/LLVM/lib/clang/22/lib/windows` with a note that
a clang upgrade must update the line. The upgrade arrived one box later. The
line is now a glob over whatever versions are there, which resolved to
`…/clang/23/lib/windows` here without anybody editing anything, and was run
under bash at the three shapes beside it before it was trusted: one clang, two
clangs side by side, and none, where the unexpanded glob must not leak into
`PATH`.

## Where the MSVC toolset lands is asked, never assumed

`C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Tools\MSVC`
on the second box, where the table above records `C:\Program Files\…` for the
first. That difference cost an hour on 2026-09-21 and it is the most
instructive thing the rebuild found.

The check said the toolset was MISSING. It had in fact installed perfectly:
the bootstrapper's own log ended `VS setup process exited with code 0` and
`Bootstrapper Successfully completed`. **A run that succeeded read as a run
that died**, because the question being asked was *is it at this path* rather
than *is it installed*, and the next move would have been to reinstall
gigabytes that were already on the disk.

`vswhere.exe` exists for exactly this question and **its own location is the
one Microsoft guarantees**:

```powershell
& "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" `
    -products * -latest -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 `
    -property installationPath
```

So the one-line check further down this file, which greps a fixed path, is
kept for the first box's record and is **not** what `provision.ps1` uses. Ask
`vswhere`; believe `vswhere`.

**The MSVC toolset row above was `NOT CONFIRMED` for half a day**, because the
first install was cut short when the machine went offline mid-run. The second
attempt (same bootstrapper line, launched detached over SSH) completed on
2026-08-31 and was believed only after the check that matters: a three-line C
program compiled, linked and ran. If a compile ever fails with the `libcmt.lib`
error below, re-run the one-line check further down before trusting this table.

**clang's target is the same one CI uses**, which is what makes this box a
faithful instrument rather than an approximation. It also means clang needs the
MSVC CRT: without it every link fails with

```
lld-link: error: could not open 'libcmt.lib': no such file or directory
```

which is the state the machine was in before the Build Tools went on, and the
first thing to re-check if a compile fails for no visible reason. The MSVC toolset
is installed from the bootstrapper at `C:\w\vs_BuildTools.exe`:

```
vs_BuildTools.exe --quiet --wait --norestart --add Microsoft.VisualStudio.Component.VC.Tools.x86.x64
```

Two traps met while installing it, both worth not meeting twice: `winget`'s
`--override` string is split when passed through PowerShell's `Start-Process
-ArgumentList`, so winget prints its own help and installs nothing — run the
bootstrapper directly instead; and the installer must be **detached**
(`Start-Process`) rather than run inline, because it outlives an SSH session.

Check the toolset in one line, and believe the check rather than this table:

```
ssh win 'ls -d "/c/Program Files/Microsoft Visual Studio/2022/BuildTools/VC/Tools/MSVC/"*/'
```

## What `~/.bashrc` adds, and why each line is load-bearing

Non-interactive SSH (`ssh win '<command>'`) reads `~/.bashrc`, not
`.bash_profile` — measured, the first PATH attempt landed in the wrong file and
`clang` stayed invisible. The file adds two directories, both required:

```
export PATH="/c/Program Files/LLVM/bin:$PATH"
export PATH="/c/Program Files/LLVM/lib/clang/22/lib/windows:$PATH"
```

The first is clang itself. The second is **the ASan runtime DLL**
(`clang_rt.asan_dynamic-x86_64.dll`): a `--sanitize` binary loads it at start
and dies `0xC0000135` (DLL not found) without it — that was `run/`'s entire 0
of 91 on this box before the line existed. The CI leg gets the same directory
through `clang -print-resource-dir` in the workflow; here the clang version is
in the path, so a clang upgrade must update this line.

## Two lessons about sessions, paid for on this box

- **Windows sshd kills every process of a session when the session closes** —
  `nohup` does not save them. A run longer than the SSH command that started it
  must be started from a session that is KEPT ALIVE (a backgrounded `ssh` from
  the Mac that simply stays connected), or it dies mid-write.
- **A killed run leaves orphans, and orphans hold files.** Two `heroes.exe` and
  a `clang.exe` survived one interrupt, held `build/harness/stdout` open, and
  Windows refuses to delete a file a handle still holds — so the NEXT run could
  not clear `build/` (`Device or resource busy`). The sweep is
  `taskkill //F //IM heroes.exe //T` (note `//` under MSYS) before any cleanup.

## The one line that builds the compiler here

From `CLAUDE.md` § Commands, plus the `/STACK:` reserve that M-argv-execution
step 13 measured as necessary (`f4d812b` — Windows gives the main thread 1 MB
where POSIX gives 8, and the recursive-descent frontend spends it):

```
clang -I runtime seed/heroes.c runtime/runtime.c \
      -Wl,/STACK:67108864 -o heroes-from-seed.exe
```

Without the reserve, `heroes build compiler/lexer.hero --dump-ir` exits **127**
with both streams empty — a killed process, not a panic. With it, exit 0, and so
does `--emit-c` on the whole compiler.

**And 127 is the wrong number to die with, because the runtime already means
something by it.** `hero_run_go` decodes a program that could not be started as
127, so a silent stack death and a missing `clang` wear the same exit code. On
2026-09-03 that cost eight diagnostic steps: a compiler built from the bare seed
line passed `heroes check` on `examples/ctime/main.hero`, died 127 on `build
--dump-ir` with `build/` left empty, and every half of the program's `extern`
group passed alone — so the chase went to `pkg-config`, `uname` and
`xcode-select` before it went to the stack. The tell is the pair: **`check`
passes and `build --dump-ir` dies with nothing written**. No spawn happens
between those two on the IR path, so a 127 there cannot be a missing program.
Read it as the stack first, rebuild with the line above, and only then look for
a spawn. That flag lives in
`compiler/cli/flags.hero::link_flags()` for every binary the compiler links —
alongside `-Wl,/INCREMENTAL:NO`, added after MSVC's incremental linker printed
its full-link notice into program stdout the harness compares byte for byte —
so a seed built by the line above passes both on.

**Since M-robustness-guards step 4 (2026-09-03) a stack death on this box is not
silent.** `runtime/parts/stack.c`'s vectored exception handler writes `panic:
stack exhausted` to stderr before the process dies, measured here with
`down(10000000)` at `-O0` and at `-O2`: the line, then exit 127. So the pair
above splits: a 127 WITH that line is the stack, a 127 with both streams empty
is a program that could not be started. The line names the failure and not the
function — `SymFromAddr` needs dbghelp initialised before the fault and a PDB
beside the binary, neither measured on this box yet — where the Mac and Linux
say `… in main.down`.

**Seed build time on the second box: 7.168 s**, measured 2026-09-21
(`real 0m7.168s`, first build after a clone, at commit `177eb835`), against
4.50 s on the Mac the same day. The compiler printed `heroes 0.2.0` and its own
tests read **675 tests, all passed** in `2m46.981s`. Two `getenv` deprecation
warnings come out of the UCRT header on the way — `_CRT_INSECURE_DEPRECATE`,
three instances, all in the seed and `compiler/cli/process.hero`. They are
warnings and the build is clean of errors; **whether they are new is unrun**,
because nothing in this file recorded the first box's warning output to compare
against.

**Seed build time on the first box: 7.7 s**, measured 2026-08-31
(`real 0m7.715s`, first build after a clone) against 3.5 s on the Mac. A full cold net run is roughly
12 minutes. The sync loop that matters: a delta `git push win main:main` from
the Mac is ~9–14 s once the bare repository has refs — the first 80 MiB push is
the only slow one.

## `$?` inside a `printf` that also runs a substitution is not the exit you think

Found 2026-09-04, measuring defect 010's repair on this box. A loop printed
`exit 0` for three programs that must fail:

```sh
./heroes.exe build "$f" -o /tmp/b.exe 2>/dev/null; printf "%s exit %s\n" "$(basename $f)" "$?"
```

In bash — the shell this box's SSH lands in — `$?` is expanded **after** the
`$(basename $f)` in the same argument list has run, so it is `basename`'s 0.
Measured here: `false; printf "%s %s\n" "$(basename /x/y)" "$?"` prints `y 0`.
The identical script in the Linux image had printed `exit 1`, because Debian's
`sh` is dash, which expands `$?` before running the substitution. Same words,
two shells, opposite readings — the shape of § "Escaping `$?` through two
shells" above, one level down. Capture the exit into a variable on the line
after the command (`code=$?`) and print the variable; never let `$?` share an
argument list with a `$(…)`.
