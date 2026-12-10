# C1, Windows half: is `curl` (and `git`) on a Windows machine, and which build

Measured 2026-12-09, 22:29 to 22:31 WEST, on the project's Windows box (appOnFly VPS, started by
`python3 -I docs/platforms/windows/power-on.py`, exit 0, `ssh win` answering 25 s after the
gateway's navigation). Scripts as run: `toolchain-open-scratch/w-windows/c1.sh` and `c1b.sh`, piped
by `ssh win 'bash -s' < <script>`; their full output is `w-windows/c1.out` and `w-windows/c1b.out`.
Trimmed below: only the SSH post-quantum warning lines are removed.

## The question

Does a Windows machine that nobody set up for Heroes have `curl` and `git`, and which `curl`?
The box is NOT a clean Windows: Git for Windows, LLVM, the GitHub CLI and Tailscale are installed
(`docs/platforms/windows/provision.ps1`). So "what a clean Windows has" is read from what the OS
itself owns (`C:\Windows\System32`, its owner, its WinSxS component), and from `where` under the
machine PATH with Git's entries taken out.

## The machine

```sh
cmd //c ver
reg query 'HKLM\SOFTWARE\Microsoft\Windows NT\CurrentVersion' //v ProductName   # and DisplayVersion, CurrentBuild, UBR, EditionID, InstallationType
```
```
Microsoft Windows [Version 10.0.26100.32690]
ProductName  Windows Server 2025 Standard
DisplayVersion 24H2   CurrentBuild 26100   UBR 0x7fb2 (32690)   EditionID ServerStandard   InstallationType Server
```

## `where curl`, `where git` (the SSH session's PATH, Git Bash's first)

```sh
cmd //c "where curl"; cmd //c "where git"; type -a curl git
```
```
C:\Program Files\Git\mingw64\bin\curl.exe
C:\Windows\System32\curl.exe
C:\Program Files\Git\mingw64\bin\git.exe
C:\Program Files\Git\cmd\git.exe
curl is /mingw64/bin/curl
curl is /c/WINDOWS/system32/curl
git is /mingw64/bin/git
git is /cmd/git
```

## The same under the machine PATH alone, and with Git's entries taken out

```sh
MP=$(powershell -NoProfile -Command "[Environment]::GetEnvironmentVariable('Path','Machine')" | tr -d '\r')
cmd //c "set PATH=$MP&& where curl & where git"
MP2=$(printf '%s' "$MP" | tr ';' '\n' | grep -v -i 'Git' | paste -sd ';')
cmd //c "set PATH=$MP2&& where curl & where git"
```
```
C:\Windows\System32\curl.exe
C:\Program Files\Git\cmd\git.exe
-- with Git's entries out:
C:\Windows\System32\curl.exe
INFO: Could not find files for the given pattern(s).
```
The machine PATH (read by the same `powershell` call) begins `C:\WINDOWS\system32`, so a process
started with it finds System32's `curl.exe` first; `C:\Program Files\Git\cmd` holds `git.exe` and
no `curl.exe` (listed: `git.exe`, `git-gui.exe`, `gitk.exe`, `git-lfs.exe`, `scalar.exe`, `tig.exe`,
two `git-*-pack.exe`, two `.cmd`, one `.ps1`).

## System32's `curl.exe`: which build, and is it the OS's

```sh
/c/Windows/System32/curl.exe --version
powershell -NoProfile -Command "(Get-Item C:\Windows\System32\curl.exe).VersionInfo | Format-List FileVersion,ProductVersion,CompanyName,FileDescription,OriginalFilename"
powershell -NoProfile -Command "(Get-Acl C:\Windows\System32\curl.exe).Owner"
ls /c/Windows/WinSxS | grep -i curl
ls -l /c/Windows/System32/curl.exe /c/Windows/SysWOW64/curl.exe
```
```
curl 8.16.0 (Windows) libcurl/8.16.0 Schannel zlib/1.3.1 WinIDN
Release-Date: 2025-09-10
Protocols: dict file ftp ftps gopher gophers http https imap imaps ipfs ipns ldap ldaps mqtt pop3 pop3s smb smbs smtp smtps telnet tftp ws wss
Features: alt-svc AsynchDNS HSTS HTTPS-proxy IDN IPv6 Kerberos Largefile libz NTLM SPNEGO SSL SSPI threadsafe Unicode UnixSockets
FileVersion 8.16.0  ProductVersion 8.16.0  CompanyName curl, https://curl.se/  FileDescription The curl executable
Owner: NT SERVICE\TrustedInstaller
amd64_curl_31bf3856ad364e35_10.0.26100.1301_none_1a384873cd299392
amd64_curl_31bf3856ad364e35_10.0.26100.7019_none_1a590da5cd111508
wow64_curl_31bf3856ad364e35_10.0.26100.1301_none_248cf2c6018a558d
wow64_curl_31bf3856ad364e35_10.0.26100.7019_none_24adb7f80171d703
742960 bytes  May  2 2026  System32/curl.exe
647760 bytes  May  2 2026  SysWOW64/curl.exe   (curl 8.16.0 (Windows) ... Schannel, the same version line)
```
`31bf3856ad364e35` is the public key token of Microsoft's own WinSxS components, and the owner is
TrustedInstaller, so this `curl.exe` is serviced by Windows Update, not installed by Git or winget.
The four WinSxS entries name component versions 10.0.26100.1301 and .7019.

Does it reach HTTPS with the system's trust store:
```sh
/c/Windows/System32/curl.exe -sS -o /dev/null -w '%{http_code} %{ssl_verify_result} %{scheme}\n' https://heroes-lang.org/
/c/Windows/System32/curl.exe -sS -o /dev/null -w '%{http_code} %{ssl_verify_result}\n' https://github.com/
```
```
200 0 https     (exit 0)
200 0           (exit 0)
```

Git for Windows' own `curl` beside it, for comparison (`/mingw64/bin/curl.exe --version`):
`curl 8.21.0 (x86_64-w64-mingw32) libcurl/8.21.0 Schannel zlib/1.3.2 brotli/1.2.0 zstd/1.5.7 libidn2/2.3.8 libpsl/0.21.5 libssh2/1.11.1 WinLDAP`.

## What System32 holds besides (`[ -e /c/Windows/System32/<f> ]`)

```
absent   git.exe          present  tar.exe (bsdtar 3.8.4 - libarchive 3.8.4)   absent bsdtar.exe
present  OpenSSH/ssh.exe  present  winhttp.dll  schannel.dll  secur32.dll  crypt32.dll
present  ncrypt.dll  ws2_32.dll  bcrypt.dll  wininet.dll
```
`find /c/Windows -maxdepth 2 -iname git.exe` printed nothing. `winget list | grep -i -E 'git|curl'`
names `Git.Git 2.55.0.3` and `GitHub.cli 2.101.0`, both installed by `provision.ps1`; no curl
package (System32's is not a winget package).

`Get-WindowsCapability -Online` (to list the optional capabilities naming curl or ssh) FAILED:
*The service cannot be started, either because it is disabled or because it has no enabled devices
associated with it.* So whether OpenSSH's client here is an optional capability or in-box is
UNRUN by that route.

## Result

- **curl: present on the OS itself.** `C:\Windows\System32\curl.exe` is curl **8.16.0 (Windows)**,
  libcurl 8.16.0 on **Schannel**, owned by TrustedInstaller, a Microsoft WinSxS component
  (10.0.26100.1301 and .7019), on Windows Server 2025 Standard 24H2, build 26100.32690. It reaches
  `https://heroes-lang.org/` and `https://github.com/` with HTTP 200 and verify result 0. With Git's
  PATH entries removed, `where curl` still finds it.
- **git: not on the OS.** No `git.exe` in System32 or under `C:\Windows` to depth 2; with Git's
  PATH entries removed, `where git` finds nothing. Every `git` on this box is Git for Windows'.
- INFERENCE, not measured here: a clean Windows 10 1803+ or 11 client also carries System32's
  `curl.exe`; this box is Server 2025, and no clean client image was run.
