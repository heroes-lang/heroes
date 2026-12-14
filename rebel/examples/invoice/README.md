# invoice

invoice: invoicing for a small business. It keeps the company's customers
and items in SQLite, issues numbered invoices and credit notes with their
VAT computed per line and per country in exact decimals, writes each
document as a PDF drawn from a layout template, with the company's logo
and, on a euro invoice, the payment QR code of a SEPA credit transfer, and
as an XLSX sheet beside it, mails the PDF to the customer in the
customer's language, and at the year's end exports the accountant's CSV,
reports the totals by VAT rate and makes the year's archive of every
document, checked against its manifest. Its customers come from a CSV or
from vCards and go out as vCards to an address book, and the payments
due on a year's invoices go out as an iCalendar a calendar program
subscribes to.

Run for real:

    heroes build rebel/examples/invoice/main.hero -o invoice
    ./invoice init invoice.toml                  # the data folder and books
    ./invoice import invoice.toml customers customers.csv
    ./invoice import invoice.toml customers address-book.vcf
    ./invoice import invoice.toml items items.csv
    ./invoice issue invoice.toml ROSSI 2026-03-02 BOOK-ATLAS=3 DESIGN-HOUR=6.5
    ./invoice issue invoice.toml HARBOR today BOOK-ATLAS=40 --rate 1.0850
    ./invoice credit invoice.toml INV-2026-0001 today BOOK-ATLAS=1
    ./invoice mail invoice.toml INV-2026-0001
    ./invoice print invoice.toml INV-2026-0001
    ./invoice export invoice.toml 2026 accounts-2026.csv
    ./invoice report invoice.toml 2026
    ./invoice archive invoice.toml 2026
    ./invoice contacts invoice.toml customers.vcf
    ./invoice calendar invoice.toml 2026 due-2026.ics

`conf/settings.hero` documents the configuration file, which names the
data folder the books (`books.db`), the documents
(`documents/<year>/<number>.pdf` and `.xlsx`) and the archives
(`archives/<year>.tar.gz`) are kept in; `cli/commands.hero` documents
every command. The mail server's password stands in the environment,
`INVOICE_SMTP__PASSWORD`, never in the file. `render/sheet.hero` documents
the layout language a company's own layout is written in.

The demo, `./invoice demo` (`main.args`), starts on loopback the SMTP
server it carries (`standins/smtp_server`), which checks each message and
its PDF before it takes it, and runs a month of a publisher's invoicing
under a fixed clock: three customers in Italy, France and the United
States, one of them with a Polish name drawn in the font the company
names, three invoices and a credit note, two requests refused, every
document mailed and one login refused, the CSV, the totals, the
archive, the customers as vCards, imported again beside an address
book's file with a card that lacks what the books need, and the payments
due as an iCalendar, read back. It prints nothing on paper: it says what
a print job would ask.
Each document is told by digests of what its files hold read back, never
by a timestamp.

Rebel's packages, and what for:

- `big`: every amount, quantity, rate and exchange rate an exact decimal,
  and the IBAN's and the RF reference's check digits on integers of any
  length;
- `sql`, `sql/sqlite`: the books;
- `i18n`, `i18n/numbers`, `i18n/dates`: the customer's language, its
  catalog of words read from `.po` files, amounts with their currency and
  days with their month's name;
- `template`: the page's layout and the mail's subject and text;
- `pdf`, `image`, `image/png`, `qr`: the document drawn, the logo read and,
  in the demo, drawn, the payment code made and drawn;
- `font`: the company's TrueType font read, its face found by name and
  the characters it shows told, for the texts the standard fonts cannot
  show, which `pdf` embeds;
- `unicode`: the code point a refusal names, of a character no font of the
  document shows;
- `printing`: a document's PDF sent to a print queue and its job waited
  for, with the options the configuration keeps;
- `xlsx`: the spreadsheet of each document;
- `mail`, `mail/smtp`: the message built, sent, and read by the stand-in;
- `csv`: the imports and the accountant's export;
- `ical/vcard`: the customers written as vCards and read from them, what
  invoicing alone keeps in `X-INVOICE-` properties;
- `ical`: the payments due on a year's invoices as an iCalendar, an
  all-day event on each due day, and in the demo read back and placed;
- `archive`, `crypto`: the year's archive and its manifest of SHA-256;
- `config`, `json`: the configuration in layers, TOML's file under the
  environment, and the values a template reads;
- `net`, `io`, `os`: the stand-in's socket, the stop, the environment,
  the stand-in on a thread of the language's own (`spawn`, a mailbox);
- `fs`, `path`, `time`, `strings`, `bytes`, `numbers`: throughout.

## Its demo

Run from the repository's root with the words of `main.args`, as the check of Rebel's programs runs it (`tests/harness/rebel_apps.hero`), it plays a whole session on this machine and prints `main.expected` byte for byte:

    heroes run rebel/examples/invoice/main.hero -- demo

## The packages it uses

Its catalogue, `heroes.toml`, reads Rebel from `../../library/0.1.0/files` and lists 34 faces on its `packages` line, each linked here to its reference: [`archive`](https://heroes-lang.org/rebel/archive/), [`big`](https://heroes-lang.org/rebel/big/), [`bytes`](https://heroes-lang.org/rebel/bytes/), [`config`](https://heroes-lang.org/rebel/config/), [`crypto`](https://heroes-lang.org/rebel/crypto/), [`csv`](https://heroes-lang.org/rebel/csv/), [`errors`](https://heroes-lang.org/rebel/errors/), [`font`](https://heroes-lang.org/rebel/font/), [`fs`](https://heroes-lang.org/rebel/fs/), [`i18n`](https://heroes-lang.org/rebel/i18n/), [`i18n/dates`](https://heroes-lang.org/rebel/i18n/dates/), [`i18n/numbers`](https://heroes-lang.org/rebel/i18n/numbers/), [`ical`](https://heroes-lang.org/rebel/ical/), [`ical/vcard`](https://heroes-lang.org/rebel/ical/vcard/), [`image`](https://heroes-lang.org/rebel/image/), [`image/png`](https://heroes-lang.org/rebel/image/png/), [`io`](https://heroes-lang.org/rebel/io/), [`json`](https://heroes-lang.org/rebel/json/), [`mail`](https://heroes-lang.org/rebel/mail/), [`mail/smtp`](https://heroes-lang.org/rebel/mail/smtp/), [`net`](https://heroes-lang.org/rebel/net/), [`numbers`](https://heroes-lang.org/rebel/numbers/), [`os`](https://heroes-lang.org/rebel/os/), [`path`](https://heroes-lang.org/rebel/path/), [`pdf`](https://heroes-lang.org/rebel/pdf/), [`printing`](https://heroes-lang.org/rebel/printing/), [`qr`](https://heroes-lang.org/rebel/qr/), [`sql`](https://heroes-lang.org/rebel/sql/), [`sql/sqlite`](https://heroes-lang.org/rebel/sql/sqlite/), [`strings`](https://heroes-lang.org/rebel/strings/), [`template`](https://heroes-lang.org/rebel/template/), [`time`](https://heroes-lang.org/rebel/time/), [`unicode`](https://heroes-lang.org/rebel/unicode/), [`xlsx`](https://heroes-lang.org/rebel/xlsx/).

## Its folders

16 folders, 44 files and 9,843 lines, this page aside; of them 41 modules, `.hero` files, of 9,692 lines.

| folder | files | lines | modules | their lines |
|---|---:|---:|---:|---:|
| `./` | 4 | 261 | 1 | 110 |
| `bank/` | 3 | 567 | 3 | 567 |
| `billing/` | 2 | 322 | 2 | 322 |
| `books/` | 3 | 614 | 3 | 614 |
| `cli/` | 1 | 412 | 1 | 412 |
| `conf/` | 1 | 461 | 1 | 461 |
| `demo/` | 5 | 1,128 | 5 | 1,128 |
| `l10n/` | 2 | 452 | 2 | 452 |
| `mailing/` | 1 | 184 | 1 | 184 |
| `model/` | 2 | 443 | 2 | 443 |
| `money/` | 1 | 349 | 1 | 349 |
| `ops/` | 4 | 867 | 4 | 867 |
| `render/` | 7 | 1,767 | 7 | 1,767 |
| `standins/` | 3 | 577 | 3 | 577 |
| `store/` | 3 | 930 | 3 | 930 |
| `tax/` | 2 | 509 | 2 | 509 |

---

This page is written by `rebel/generators/rebel_index/`, never by hand, from the program's own files: its `main.hero`'s opening comment, its catalogue `heroes.toml`, its `main.args` and what its folders hold. Change those, then run `heroes run rebel/generators/rebel_index/main.hero -- write ./heroes` from the repository's root; `check` in place of `write` says whether this page is still what they make.
