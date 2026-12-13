# auth

auth: an identity server, a small Keycloak. People sign up with a password
and prove their address by a mailed link, add TOTP from a QR code and
passkeys (WebAuthn), and log in to the applications registered in its
configuration by OpenID Connect: the authorization code with PKCE, ID and
access tokens as JWTs signed by a key the system's keyring keeps and
published as a JWK set, refresh tokens rotated with replay detection,
revocation and introspection. People of the organisation's LDAP directory
are imported every night and log in with their directory password; a
service account logs in by SCRAM-SHA-256 over HTTP to run the import. And
people of a company sign in through its SAML identity provider, auth its
service provider: an answer whose XML signature does not hold for the
configured certificate is refused.

    heroes build rebel/examples/auth/main.hero -o auth
    auth serve auth.toml          # serve, the configuration `core/settings` shows
    auth import auth.toml         # run the directory import once
    auth verifier directory-sync  # a service account's SCRAM verifier, the password on stdin
    auth demo build/auth/demo     # the demonstration, its folder made and removed

The demonstration runs every flow once on loopback, against stand-ins of a
mail server, a directory and a SAML identity provider it carries, with a
fixed clock and seeded draws, and prints what each step asked and what came
back.

Rebel's packages, and what for:

- `web` routes the server's requests; `http` reads and writes them, and is
  the client of the demonstration's browser and service account;
- `oauth2` is the demonstration's relying party (discovery, PKCE, the code's
  exchange, the ID token's verification, refresh, revocation,
  introspection), and computes the server's own S256 check;
- `jose` signs and verifies every JWT and writes the JWK set;
  `crypto/keypairs` makes the authenticator's keys sign; `crypto` hashes
  (Argon2id for passwords, SHA-256, HMAC and PBKDF2 for SCRAM, TOTP);
- `webauthn` verifies passkey registrations and assertions; `x509` checks an
  attestation's certificate chain; `asn1` writes the authenticator vendor's
  certificates and the directory stand-in's BER; `cbor` the authenticator's
  attestation objects; `pem` the certificates' files;
- `keyring` keeps the signing key and the SMTP and LDAP passwords; `mail`
  writes the verification message and reads it back; `mail/smtp` submits it;
  `ldap` reads the directory and binds as a person to check a password;
  `scram` is the service account's client; `qr` draws the TOTP enrolment;
- `saml` makes auth a SAML service provider: it writes the authentication
  request and the metadata, and checks the answer the browser posts back;
  `xmldsig` checks that answer's signature against the configured
  certificate, and signs the identity provider stand-in's; `xml` writes the
  stand-in's answer and reads the request, which `compress` inflates;
- `random` and `uuid` make every identifier and token, `time` the clock and
  the import's cron schedule; `toml` reads the configuration; `json`, `fs`,
  `path`, `net`, `io`, `threads`, `os`, `url`, `strings`, `bytes`,
  `numbers` and `maps` do the rest.

## Its demo

Run from the repository's root with the words of `main.args`, as the check of Rebel's programs runs it (`tests/harness/rebel_apps.hero`), it plays a whole session on this machine and prints `main.expected` byte for byte:

    heroes run rebel/examples/auth/main.hero -- demo build/auth/demo

## The packages it uses

Its catalogue, `heroes.toml`, reads Rebel from `../../library/0.1.0/files` and lists 39 faces on its `packages` line, each linked here to its reference: [`asn1`](https://heroes-lang.org/rebel/asn1/), [`bytes`](https://heroes-lang.org/rebel/bytes/), [`cbor`](https://heroes-lang.org/rebel/cbor/), [`compress`](https://heroes-lang.org/rebel/compress/), [`crypto`](https://heroes-lang.org/rebel/crypto/), [`crypto/keypairs`](https://heroes-lang.org/rebel/crypto/keypairs/), [`errors`](https://heroes-lang.org/rebel/errors/), [`fs`](https://heroes-lang.org/rebel/fs/), [`http`](https://heroes-lang.org/rebel/http/), [`io`](https://heroes-lang.org/rebel/io/), [`jose`](https://heroes-lang.org/rebel/jose/), [`json`](https://heroes-lang.org/rebel/json/), [`keyring`](https://heroes-lang.org/rebel/keyring/), [`ldap`](https://heroes-lang.org/rebel/ldap/), [`mail`](https://heroes-lang.org/rebel/mail/), [`mail/smtp`](https://heroes-lang.org/rebel/mail/smtp/), [`maps`](https://heroes-lang.org/rebel/maps/), [`net`](https://heroes-lang.org/rebel/net/), [`numbers`](https://heroes-lang.org/rebel/numbers/), [`oauth2`](https://heroes-lang.org/rebel/oauth2/), [`os`](https://heroes-lang.org/rebel/os/), [`path`](https://heroes-lang.org/rebel/path/), [`pem`](https://heroes-lang.org/rebel/pem/), [`qr`](https://heroes-lang.org/rebel/qr/), [`random`](https://heroes-lang.org/rebel/random/), [`saml`](https://heroes-lang.org/rebel/saml/), [`scram`](https://heroes-lang.org/rebel/scram/), [`strings`](https://heroes-lang.org/rebel/strings/), [`threads`](https://heroes-lang.org/rebel/threads/), [`time`](https://heroes-lang.org/rebel/time/), [`toml`](https://heroes-lang.org/rebel/toml/), [`url`](https://heroes-lang.org/rebel/url/), [`uuid`](https://heroes-lang.org/rebel/uuid/), [`web`](https://heroes-lang.org/rebel/web/), [`web/chain`](https://heroes-lang.org/rebel/web/chain/), [`webauthn`](https://heroes-lang.org/rebel/webauthn/), [`x509`](https://heroes-lang.org/rebel/x509/), [`xml`](https://heroes-lang.org/rebel/xml/), [`xmldsig`](https://heroes-lang.org/rebel/xmldsig/).

## Its folders

14 folders, 47 files and 8,912 lines, this page aside; of them 44 modules, `.hero` files, of 8,752 lines.

| folder | files | lines | modules | their lines |
|---|---:|---:|---:|---:|
| `./` | 4 | 331 | 1 | 171 |
| `accounts/` | 3 | 677 | 3 | 677 |
| `api/` | 5 | 1,298 | 5 | 1,298 |
| `core/` | 4 | 784 | 4 | 784 |
| `demo/` | 11 | 1,900 | 11 | 1,900 |
| `directory/` | 1 | 261 | 1 | 261 |
| `federation/` | 1 | 353 | 1 | 353 |
| `mail/` | 1 | 98 | 1 | 98 |
| `oauth/` | 4 | 729 | 4 | 729 |
| `passkeys/` | 2 | 261 | 2 | 261 |
| `server/` | 4 | 594 | 4 | 594 |
| `service/` | 1 | 249 | 1 | 249 |
| `standins/` | 5 | 1,256 | 5 | 1,256 |
| `totp/` | 1 | 121 | 1 | 121 |

---

This page is written by `rebel/generators/rebel_index/`, never by hand, from the program's own files: its `main.hero`'s opening comment, its catalogue `heroes.toml`, its `main.args` and what its folders hold. Change those, then run `heroes run rebel/generators/rebel_index/main.hero -- write ./heroes` from the repository's root; `check` in place of `write` says whether this page is still what they make.
