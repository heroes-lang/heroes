# notes

notes: a multi-user publishing service, a small blog and notes server
written on Rebel's `web`. People register, sign in, write notes in
Markdown with tags, comment on each other's notes, and search them; the
site's pages and a JSON API with bearer tokens serve the same notes, a
WebSocket tells an author of a new comment as it is written, and an Atom
feed carries the newest notes to a feed reader. Each comment is checked by
a comment-check service on Akismet's protocol before it is written, where
the settings name one, and an operator's listener on a port of its own
answers liveness and readiness, where they name it. At SIGTERM or Ctrl-C
the server stops gracefully and alone (panel 256's R10): the requests in
flight answered, a handler's outbound call among them, every WebSocket's
closing handshake finished, and the operator's listener answering on,
`/readyz` 503, until the site has stopped. On Windows, which counts Ctrl-C
alone and whose `poll` waits on sockets alone, the two signals are the
process's stop instead, which fails every wait at once.

    heroes build rebel/examples/notes/main.hero -o notes
    ./notes init notes.toml               # a settings file with fresh keys
    ./notes serve --config notes.toml     # serves until SIGTERM or Ctrl-C
    ./notes migrate --config notes.toml   # applies the schema's migrations
    ./notes routes                        # prints every route
    ./notes demo                          # the self-contained session below

`demo` starts the server on loopback port 0 with a fresh SQLite database
under `build/notes-demo/` and a fixed clock, the operator's listener beside
it and a comment-check stand-in on loopback (`standins/`), drives it with
its own client on a second thread, and prints a transcript that is the same
on every run. It stops the server through its control mailbox while a
comment's handler waits on the check, which is answered in the grace,
finishes the WebSocket's closing handshake, asks the operator's listener
beside the stopped site, stops it and the stand-in, each by its own
mailbox, and removes its folder.

Rebel's packages, and what for: `web` routes, groups, sessions in signed
cookies, CSRF tokens, rate limits, request ids, recovery, entity tags,
security headers, gzip, static files and health answers; `http` reads and
writes the messages, negotiates types and languages, asks the comment
check, and is the demo's client with a cookie jar judged by
`http/suffixes`; `template` renders the pages in its HTML mode, and
`template/sanitized` writes a note's and its comments' HTML into a page,
each cleaned where it lands by its own `html/sanitize` allow-list;
`markdown` writes that HTML, and the API's and the feed's, cleaned there;
`html` reads the pages in the demo's client; `json` is every API body; `sql`,
`sql/sqlite`, `sql/build` and `sql/migrate` hold the accounts, notes, tags
and comments; `search` ranks full-text search by BM25; `crypto` hashes
passwords with Argon2id; `jose` signs the API's tokens; `uuid` names
comments and tokens; `websocket` is the live channel and `poll` serves it
beside the pages on one thread, and the operator's listener and the
stand-in each on its own; `openapi` describes the API, adds its routes,
checks its requests and serves its document; `xml` writes the Atom feed;
`i18n` and `i18n/dates` write the pages in English or Italian with their
dates; `log` writes JSON lines, `metrics` serves Prometheus's text;
`config`, `toml` and `flags` read the settings in layers; `time`, `net`,
`os`, `fs`, `io`, `strings`, `bytes`, `maps`, `numbers` and `url` do the
rest. The server's loop owns the state, and its workers, the operator's
listener and the demo's client run on threads of the language's own
(`spawn`, mailboxes).

## Its demo

Run from the repository's root with the words of `main.args`, as the check of Rebel's programs runs it (`tests/harness/rebel_apps.hero`), it plays a whole session on this machine and prints `main.expected` byte for byte:

    heroes run rebel/examples/notes/main.hero -- demo

## The packages it uses

Its catalogue, `heroes.toml`, reads Rebel from `../../library/0.1.0/files` and lists 40 faces on its `packages` line, each linked here to its reference: [`bytes`](https://heroes-lang.org/rebel/bytes/), [`config`](https://heroes-lang.org/rebel/config/), [`crypto`](https://heroes-lang.org/rebel/crypto/), [`errors`](https://heroes-lang.org/rebel/errors/), [`flags`](https://heroes-lang.org/rebel/flags/), [`fs`](https://heroes-lang.org/rebel/fs/), [`html`](https://heroes-lang.org/rebel/html/), [`html/sanitize`](https://heroes-lang.org/rebel/html/sanitize/), [`http`](https://heroes-lang.org/rebel/http/), [`http/suffixes`](https://heroes-lang.org/rebel/http/suffixes/), [`i18n`](https://heroes-lang.org/rebel/i18n/), [`i18n/dates`](https://heroes-lang.org/rebel/i18n/dates/), [`io`](https://heroes-lang.org/rebel/io/), [`jose`](https://heroes-lang.org/rebel/jose/), [`json`](https://heroes-lang.org/rebel/json/), [`log`](https://heroes-lang.org/rebel/log/), [`maps`](https://heroes-lang.org/rebel/maps/), [`markdown`](https://heroes-lang.org/rebel/markdown/), [`metrics`](https://heroes-lang.org/rebel/metrics/), [`net`](https://heroes-lang.org/rebel/net/), [`numbers`](https://heroes-lang.org/rebel/numbers/), [`openapi`](https://heroes-lang.org/rebel/openapi/), [`os`](https://heroes-lang.org/rebel/os/), [`poll`](https://heroes-lang.org/rebel/poll/), [`search`](https://heroes-lang.org/rebel/search/), [`sql`](https://heroes-lang.org/rebel/sql/), [`sql/build`](https://heroes-lang.org/rebel/sql/build/), [`sql/migrate`](https://heroes-lang.org/rebel/sql/migrate/), [`sql/sqlite`](https://heroes-lang.org/rebel/sql/sqlite/), [`strings`](https://heroes-lang.org/rebel/strings/), [`template`](https://heroes-lang.org/rebel/template/), [`template/sanitized`](https://heroes-lang.org/rebel/template/sanitized/), [`time`](https://heroes-lang.org/rebel/time/), [`toml`](https://heroes-lang.org/rebel/toml/), [`url`](https://heroes-lang.org/rebel/url/), [`uuid`](https://heroes-lang.org/rebel/uuid/), [`web`](https://heroes-lang.org/rebel/web/), [`web/chain`](https://heroes-lang.org/rebel/web/chain/), [`websocket`](https://heroes-lang.org/rebel/websocket/), [`xml`](https://heroes-lang.org/rebel/xml/).

## Its folders

14 folders, 58 files and 10,670 lines, this page aside; of them 55 modules, `.hero` files, of 10,542 lines.

| folder | files | lines | modules | their lines |
|---|---:|---:|---:|---:|
| `./` | 4 | 271 | 1 | 143 |
| `api/` | 4 | 832 | 4 | 832 |
| `app/` | 3 | 746 | 3 | 746 |
| `auth/` | 3 | 418 | 3 | 418 |
| `config/` | 1 | 439 | 1 | 439 |
| `demo/` | 10 | 1,274 | 10 | 1,274 |
| `domain/` | 7 | 924 | 7 | 924 |
| `http/` | 9 | 2,382 | 9 | 2,382 |
| `moderation/` | 1 | 211 | 1 | 211 |
| `ops/` | 2 | 395 | 2 | 395 |
| `realtime/` | 1 | 288 | 1 | 288 |
| `standins/` | 1 | 368 | 1 | 368 |
| `store/` | 6 | 1,121 | 6 | 1,121 |
| `views/` | 6 | 1,001 | 6 | 1,001 |

---

This page is written by `rebel/generators/rebel_index/`, never by hand, from the program's own files: its `main.hero`'s opening comment, its catalogue `heroes.toml`, its `main.args` and what its folders hold. Change those, then run `heroes run rebel/generators/rebel_index/main.hero -- write ./heroes` from the repository's root; `check` in place of `write` says whether this page is still what they make.
