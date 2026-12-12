# backup

backup: a deduplicating, encrypted backup tool in the family of restic
and borg. A folder is backed up as a snapshot into a repository, kept in
a folder, in a bucket of any S3 service or in a folder of an SFTP server
reached over SSH: every file cut into chunks
where its content says, each chunk named by a keyed hash, stored once
however many files and snapshots hold it, compressed by Zstandard where
that helps, and sealed by AES-256-GCM under a master key that only the
repository's password opens. A run reads only the files that changed
since the last snapshot of the same folder, and stores only the chunks
the repository lacks, asking a Bloom filter before the index. A file's
access list and extended attributes are kept beside its bytes. A
snapshot, or one path of it, is restored with every chunk and every
file checked, and the lists and attributes put back where the system
takes them; old snapshots are forgotten by a retention policy and
what they alone held is pruned; a snapshot is exported as a tar
archive; a repository is copied offsite, still sealed.

Run for real:

    heroes build rebel/examples/backup/main.hero -O2 -o backup
    export BACKUP_REPOSITORY=/var/backups/repo    # or s3:https://host/bucket/prefix
                                                  # or sftp:user@host:/srv/repo
    ./backup init                                 # asks the password twice
    ./backup run ~/Documents                      # the AWS_* variables for a bucket
    ./backup snapshots
    ./backup restore latest --target /tmp/restored [--path reports/a.txt]
    ./backup forget --keep-daily 7 --keep-weekly 4 --prune
    ./backup prune
    ./backup check
    ./backup export latest --output documents.tar.gz
    ./backup copy --to s3://offsite-bucket/laptop
    ./backup copy --to sftp://ada@nas.local:2222/backups/laptop

The password is read from `--password-file` (`BACKUP_PASSWORD_FILE`),
else `BACKUP_PASSWORD`, else the terminal. An SFTP server is signed in
to with the key `--key-file` names (`BACKUP_KEY_FILE`), else
`~/.ssh/id_ed25519` or `~/.ssh/id_ecdsa`, and its host key is checked
against `--known-hosts` (`BACKUP_KNOWN_HOSTS`), else
`~/.ssh/known_hosts`: a host the file does not name is refused, as
`ssh` refuses it with `StrictHostKeyChecking yes`. A folder may hold a
`.backupignore` file, read as git reads a `.gitignore`. Build it with
`-O2`: the cryptography and the codecs are Heroes, and the password's
cost is calibrated to half a second on the machine that makes the
repository.

The demo, `./backup demo`, writes a folder under `build/backup-demo/`,
backs it up three times with edits between, lists the snapshots with
the deduplication ratio, restores and compares, forgets and prunes,
checks, exports a tar archive and reads it back; copies the repository
to an SFTP stand-in it starts on loopback, gives one file an extended
attribute and an access list, backs the folder up there and restores it
from there with both, and is refused with a key the server does not know
and with a `known_hosts` holding another key; copies the repository to
an S3 stand-in it starts on loopback and restores from there; and last
changes a byte of a pack for the check to find; its transcript is
`main.expected`.

Rebel's packages, and what for:

- `chunks`: the line ends a text file is cut at;
- `hash`: the chunker's table (XXH64 under the repository's seed) and
  the Bloom filter's places; the stand-in's CRC-32 check;
- `crypto`: the HMAC-SHA256 that names chunks, trees and snapshots, the
  SHA-256 of every file, scrypt for the password; SigV4's HMACs in the
  S3 stand-in, and the SSH stand-in's exchange hash;
- `crypto/seal`: AES-256-GCM over every object the repository writes;
  the SSH stand-in's packets, sealed both ways;
- `crypto/keypairs`: the SSH stand-in's side of the key exchange, its
  ephemeral P-256 key agreed with the client's;
- `compress/zstd`: every chunk and record, where it is smaller;
- `compress`: telling a file compressed already by gzip or zlib, which
  is stored as it is; the demo's gzip log;
- `containers/indexed`: the chunk index, whose positions the pruner
  marks; `containers/bits`: the Bloom filter and the pruner's marks;
- `s3`: the repository in a bucket, and the signing the stand-in checks;
  `retries`: the backoff of every S3 request;
- `archive`: `export` as tar, and the demo's reading of it back;
- `fs`, `path`: the folders walked, restored and written, the
  `.backupignore` files, the folder storage; the SFTP stand-in's folder;
- `fs/acl`: each file's and folder's access list, kept where it says
  more than the permission bits, and written back by a restore;
- `fs/xattr`: each path's extended attributes, a link's own included,
  kept and written back the same way;
- `ssh`, `sftp`: the repository in a folder of an SFTP server, its host
  key checked against `known_hosts` and the user signed in by key; the
  stand-in's host key, its signature of the exchange and its check of
  the user's;
- `term`: the progress bar, the table of snapshots, the password typed;
  `flags`: the command line;
- `json`: every record the repository holds;
- `http`, `net`, `url`: the S3 stand-in, on a thread of the language's
  own (`spawn`, a mailbox); `net`: the SFTP stand-in's listener too, on
  a thread of its own;
- `io`, `os`, `time`, `bytes`, `strings`, `numbers`: throughout.

## Its demo

Run from the repository's root with the words of `main.args`, as the check of Rebel's programs runs it (`tests/harness/rebel_apps.hero`), it plays a whole session on this machine and prints `main.expected` byte for byte:

    heroes run rebel/examples/backup/main.hero -- demo

## The packages it uses

Its catalogue, `heroes.toml`, reads Rebel from `../../library/0.1.0/files` and lists 31 faces on its `packages` line, each linked here to its reference: [`archive`](https://heroes-lang.org/rebel/archive/), [`bytes`](https://heroes-lang.org/rebel/bytes/), [`chunks`](https://heroes-lang.org/rebel/chunks/), [`compress`](https://heroes-lang.org/rebel/compress/), [`compress/zstd`](https://heroes-lang.org/rebel/compress/zstd/), [`containers/bits`](https://heroes-lang.org/rebel/containers/bits/), [`containers/indexed`](https://heroes-lang.org/rebel/containers/indexed/), [`crypto`](https://heroes-lang.org/rebel/crypto/), [`crypto/keypairs`](https://heroes-lang.org/rebel/crypto/keypairs/), [`crypto/seal`](https://heroes-lang.org/rebel/crypto/seal/), [`errors`](https://heroes-lang.org/rebel/errors/), [`flags`](https://heroes-lang.org/rebel/flags/), [`fs`](https://heroes-lang.org/rebel/fs/), [`fs/acl`](https://heroes-lang.org/rebel/fs/acl/), [`fs/xattr`](https://heroes-lang.org/rebel/fs/xattr/), [`hash`](https://heroes-lang.org/rebel/hash/), [`http`](https://heroes-lang.org/rebel/http/), [`io`](https://heroes-lang.org/rebel/io/), [`json`](https://heroes-lang.org/rebel/json/), [`net`](https://heroes-lang.org/rebel/net/), [`numbers`](https://heroes-lang.org/rebel/numbers/), [`os`](https://heroes-lang.org/rebel/os/), [`path`](https://heroes-lang.org/rebel/path/), [`retries`](https://heroes-lang.org/rebel/retries/), [`s3`](https://heroes-lang.org/rebel/s3/), [`sftp`](https://heroes-lang.org/rebel/sftp/), [`ssh`](https://heroes-lang.org/rebel/ssh/), [`strings`](https://heroes-lang.org/rebel/strings/), [`term`](https://heroes-lang.org/rebel/term/), [`time`](https://heroes-lang.org/rebel/time/), [`url`](https://heroes-lang.org/rebel/url/).

## Its folders

10 folders, 58 files and 12,302 lines, this page aside; of them 55 modules, `.hero` files, of 12,160 lines.

| folder | files | lines | modules | their lines |
|---|---:|---:|---:|---:|
| `./` | 4 | 256 | 1 | 114 |
| `chunking/` | 2 | 392 | 2 | 392 |
| `cli/` | 5 | 1,034 | 5 | 1,034 |
| `demo/` | 6 | 1,482 | 6 | 1,482 |
| `engine/` | 10 | 2,006 | 10 | 2,006 |
| `model/` | 3 | 822 | 3 | 822 |
| `repo/` | 10 | 1,945 | 10 | 1,945 |
| `standins/` | 9 | 2,697 | 9 | 2,697 |
| `store/` | 6 | 1,242 | 6 | 1,242 |
| `vault/` | 3 | 426 | 3 | 426 |

---

This page is written by `rebel/generators/rebel_index/`, never by hand, from the program's own files: its `main.hero`'s opening comment, its catalogue `heroes.toml`, its `main.args` and what its folders hold. Change those, then run `heroes run rebel/generators/rebel_index/main.hero -- write ./heroes` from the repository's root; `check` in place of `write` says whether this page is still what they make.
