# monitor

monitor: a system monitor with alerts and a terminal dashboard, in the
family of htop, Netdata and supervisord in small. It runs the services a
configuration names and keeps them running (restarted with a backoff
that doubles, in the order their dependencies give, a failure impairing
whatever depends on it), reads what their processes hold and spend,
watches files and folders for changes, reads a sensor on a serial port,
judges alert rules over every figure with thresholds and durations, runs
a notifier at each alert that fires or resolves, sounds a chime and files
a line in the system's own log for it, writes its journal and its
services' output to rotating log files, exports its metrics, spans and
journal over OTLP, answers other tools on a control socket, and draws its
dashboard on the terminal. It installs itself as a service of the system
(a systemd unit, a launchd job, a Windows service), and is that service
when the system starts it.

Run it for real with a configuration file (`conf/reading` shows its
form):

    monitor check --config /etc/monitor.toml
    monitor run --config /etc/monitor.toml --dashboard
    monitor ctl --config /etc/monitor.toml alerts
    monitor ctl --config /etc/monitor.toml ack temperature-high
    monitor ctl --config /etc/monitor.toml restart cache
    monitor bench --config /etc/monitor.toml
    monitor service install --config /etc/monitor.toml
    monitor service status --config /etc/monitor.toml
    monitor service unit --config monitor.toml --for systemd --program /usr/bin/monitor

`monitor demo` runs the scripted demo: four services (this program again,
as `monitor workload service`), two watched folders it edits, a
thermometer on a pseudo-terminal and an OpenTelemetry collector on
loopback, both stand-ins it serves on its first thread, through fourteen
minutes of a fixed clock; it prints the events, four dashboard frames, the
operator's tools run in other processes (the systemd unit it would install
among them), and an account that reads the same on every run. Its chimes
are written as WAV files, read back, and played on the null device, so
nothing sounds; its alerts are filed in the system's own log. Two lines
differ by machine: the account's `system log, ...`, which names where the
lines went (the journal, `/dev/log`, the unified log, the Event Log) or
says the machine has none; and the transcript's last, `serial: ...`, where
the system makes no pseudo-terminal (Windows) and the thermometer's
readings are handed in.

The packages of Rebel it uses, and what for:

- `process`, `os`: the services run, fed, ended and reaped; their memory
  and processor time; the machine's processors, memory, load and network;
  the program's own path, its stop on Ctrl-C;
- `ipc`: the control socket and its messages, who is at its other end, and
  the lock that keeps a second monitor of one configuration out;
- `poll`: the one loop over the timer, the services' pipes, the watches
  and the terminal; the stand-ins' loop;
- `serial`: the sensor's port, and the demo's pseudo-terminal;
- `audio`: the chimes, their default tones made, written and read back as
  WAV files, played on a device of the system's;
- `syslog`: each alert that fires or resolves filed in the system's log;
- `service`: the monitor as the service the system started, Windows'
  Service Control Manager's controls in its loop, systemd's readiness,
  status and watchdog notices;
- `service/manage`: `monitor service`, the monitor installed, started,
  stopped, asked and removed as a systemd unit, a launchd job or a
  Windows service, and the unit printed for another machine;
- `fs/watch`, `fs`, `path`: the watched paths, their snapshots, the log
  folder;
- `metrics`, `otlp`, `tracing`: the registry, its export, the collections'
  spans and the journal as log records;
- `log`, `log/files`: the journal's lines and every log file's rotation;
- `stats`: the figures of a rule's window: mean, 95th percentile, slope;
- `graphs`: the services' start stages, stop order, cycles refused, and
  the failures that propagate;
- `tui`, `term`: the dashboard, its frames and keys; the status table;
- `bench`: the self-benchmark;
- `time`: the monitor's clock, durations, the demo's fixed clock;
- `toml`, `flags`, `json`, `protobuf`, `http`, `net`, `compress`,
  `numbers`, `strings`, `bytes`, `maps`, `math`, `errors`, `io`: the
  configuration, the command line, the control protocol, the collector
  stand-in; the demo's two threads are the language's own (`spawn`).

## Its demo

Run from the repository's root with the words of `main.args`, as the check of Rebel's programs runs it (`tests/harness/rebel_apps.hero`), it plays a whole session on this machine and prints `main.expected` byte for byte:

    heroes run rebel/examples/monitor/main.hero -- demo

A line `main.varies` names is printed in another form where another machine decides it, each form written there.

## The packages it uses

Its catalogue, `heroes.toml`, reads Rebel from `../../library/0.1.0/files` and lists 37 faces on its `packages` line, each linked here to its reference: [`audio`](https://heroes-lang.org/rebel/audio/), [`bench`](https://heroes-lang.org/rebel/bench/), [`bytes`](https://heroes-lang.org/rebel/bytes/), [`compress`](https://heroes-lang.org/rebel/compress/), [`errors`](https://heroes-lang.org/rebel/errors/), [`flags`](https://heroes-lang.org/rebel/flags/), [`fs`](https://heroes-lang.org/rebel/fs/), [`fs/watch`](https://heroes-lang.org/rebel/fs/watch/), [`graphs`](https://heroes-lang.org/rebel/graphs/), [`http`](https://heroes-lang.org/rebel/http/), [`io`](https://heroes-lang.org/rebel/io/), [`ipc`](https://heroes-lang.org/rebel/ipc/), [`json`](https://heroes-lang.org/rebel/json/), [`log`](https://heroes-lang.org/rebel/log/), [`log/files`](https://heroes-lang.org/rebel/log/files/), [`maps`](https://heroes-lang.org/rebel/maps/), [`math`](https://heroes-lang.org/rebel/math/), [`metrics`](https://heroes-lang.org/rebel/metrics/), [`net`](https://heroes-lang.org/rebel/net/), [`numbers`](https://heroes-lang.org/rebel/numbers/), [`os`](https://heroes-lang.org/rebel/os/), [`otlp`](https://heroes-lang.org/rebel/otlp/), [`path`](https://heroes-lang.org/rebel/path/), [`poll`](https://heroes-lang.org/rebel/poll/), [`process`](https://heroes-lang.org/rebel/process/), [`protobuf`](https://heroes-lang.org/rebel/protobuf/), [`serial`](https://heroes-lang.org/rebel/serial/), [`service`](https://heroes-lang.org/rebel/service/), [`service/manage`](https://heroes-lang.org/rebel/service/manage/), [`stats`](https://heroes-lang.org/rebel/stats/), [`strings`](https://heroes-lang.org/rebel/strings/), [`syslog`](https://heroes-lang.org/rebel/syslog/), [`term`](https://heroes-lang.org/rebel/term/), [`time`](https://heroes-lang.org/rebel/time/), [`toml`](https://heroes-lang.org/rebel/toml/), [`tracing`](https://heroes-lang.org/rebel/tracing/), [`tui`](https://heroes-lang.org/rebel/tui/).

## Its folders

17 folders, 49 files and 10,413 lines, this page aside; of them 45 modules, `.hero` files, of 10,040 lines.

| folder | files | lines | modules | their lines |
|---|---:|---:|---:|---:|
| `./` | 5 | 575 | 1 | 202 |
| `alerts/` | 2 | 691 | 2 | 691 |
| `bench/` | 1 | 137 | 1 | 137 |
| `cli/` | 2 | 374 | 2 | 374 |
| `collect/` | 4 | 925 | 4 | 925 |
| `conf/` | 2 | 905 | 2 | 905 |
| `control/` | 4 | 424 | 4 | 424 |
| `dash/` | 3 | 587 | 3 | 587 |
| `demo/` | 4 | 896 | 4 | 896 |
| `engine/` | 5 | 1,434 | 5 | 1,434 |
| `journal/` | 2 | 295 | 2 | 295 |
| `series/` | 2 | 372 | 2 | 372 |
| `services/` | 4 | 1,006 | 4 | 1,006 |
| `standins/` | 4 | 758 | 4 | 758 |
| `system/` | 2 | 434 | 2 | 434 |
| `telemetry/` | 2 | 450 | 2 | 450 |
| `workload/` | 1 | 150 | 1 | 150 |

---

This page is written by `rebel/generators/rebel_index/`, never by hand, from the program's own files: its `main.hero`'s opening comment, its catalogue `heroes.toml`, its `main.args` and what its folders hold. Change those, then run `heroes run rebel/generators/rebel_index/main.hero -- write ./heroes` from the repository's root; `check` in place of `write` says whether this page is still what they make.
