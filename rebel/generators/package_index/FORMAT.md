# The package index's format, as heroes 0.8.0 reads it

Written 2026-12-24 for three programs: the client (`compiler/fetch/`), the generator with the signer (this folder,
`signer/`) and the uploader (`uploader/`). It rests on panel 277 (R2 to R4, R7 to R9, R12, R14, R15), provisional, the
author's ratification pending. **A 0.8.0 left behind is never taught**: once a real head is signed, a line here changes
by what is added where this page says an addition is passed over, and by nothing else.

`example/index/` is a small index made by this page, `example/tree/` the files it publishes, its log signed by the compiler's test
keys. `heroes test` of `format_example.hero` holds both to this page: a block whose first line names a file is that file, byte
for byte, and `records read` is a table of cases. Sums and streams were made apart, by Python's `hashlib` and `gzip`.

## The folder

An index is a folder of files. A host serves each but `_origin` at `<address>/<path>`, exactly as it stands, with `200`,
and answers `404` for `_origin` and for a path that is not here, never a page. No file carries a `Content-Encoding` of its
own making: a stream is a file, not a coding of one.

| path | what it holds | who reads it | changes |
|---|---|---|---|
| `_log/checkpoint` | the signed head | client | **yes, serve it fresh** |
| `_log/tile/entries/<N>[.p/<W>]` | the log's records | client | never |
| `_log/tile/<L>/<N>[.p/<W>]`, `_log/leaf/<64 hex>` | the tree's hashes, a record's place | a later client | never |
| `<name>/<version>/list` | the version's listing | client | never |
| `<name>/_streams/<2 hex>/<62 hex>` | the bytes of one folder of files | client | never |
| `<name>/<version>/places` | where else the bytes stand | client | yes, fresh |
| `<name>/<version>/compilers` | which releases check it | client | yes, fresh |
| `<name>/versions`, `<name>/publisher`, `<name>/_withdrawn`, `<name>/<version>/_builds` | what the signer reads | signer | yes |
| `_origin` | the origin of the log the folder is written for, alone on its line, `index.heroes-lang.org/_log` | generator, signer, uploader; **never served** | never |

*Never* means for ever: once served, a path is never changed and never dropped, a partial tile of an older head included.
*Fresh* means that a cache asks the host again each time (`Cache-Control: no-cache`); the rest may be kept for ever. A file goes
up before the file that names it: streams, `list`, the log's tiles, `checkpoint`. There is no `files/` folder: streams alone.
A host that changes deployment may serve the new `checkpoint` and then, for a second or two, the files of the one before, so a
client that has nowhere else to ask and finds no file its signed head counts asks once more, from `checkpoint`, two seconds later;
so it asks once more for a `list` or a stream of a version the log holds, one such wait for all it places.

## A listing and its `sum`

One line a file, in the order of the paths' bytes, each once, every line ended by one line feed:

    <sha384> <sha3-384> <size>  <path>

The two hashes are of the file's bytes, 96 lowercase hexadecimal digits each; the size is its bytes in decimal, no sign and
no leading zero, `0` for an empty file; one space, one space, two spaces. The `sum` is `sha384-` and the SHA-384 of that
whole text, one space, `sha3-384-` and the SHA3-384 of the same text. A tree fetched from git or placed on a disk has the
same listing and the same `sum`. A listing holds at least one line, and any other shape is refused.

**A path** is UTF-8, its parts joined by `/`. Refused: an empty path or part; a part `.`; `..` anywhere; a control
character; any of `\ : < > " | ? *`; a part `.git` in any case; `heroes.list` at the root; a part of more than 255 bytes; a part
ending in a dot or a space; a part whose text before its first dot, spaces at its end dropped, is in any case `con`, `prn`,
`aux`, `nul`, `conin$`, `conout$`, or `com` or `lpt` with one of `0` to `9`, `¹`, `²`, `³`; a path that is a file and a
folder; and two paths, or two folders above them, that differ and are one under Unicode's canonical caseless match
(definition D145: NFD, full case folding, NFD) once the characters nobody sees, those of the property
`Default_Ignorable_Code_Point`, are left out of both: `ab` and `a<U+200D>b` are one name, as a Linux folder made to
ignore case holds them. The tables are Unicode 17.0.0's. A link is not a file and is refused where the listing is made.

```example/index/kit/1.0.0/list
26ef118f2f89eef186c8fe55afa74b6e103e487be838239e6b3ab41c4f914a0bbb19566b92bb3d64e0ae0f894dbc3789 28c458153ce2b77bc336a63f4c8813201ae915fda4917b9cdff63e5bbd0b923bd9bc13618fc3333c0321b5fa169b138f 4  a/b.txt
38b060a751ac96384cd9327eb1b1e36a21fdb71114be07434c0cc7bf63f6e1da274edebfe76f65fbd51ad2f14898b95b 0c63a75b845e4f7d01107d852e4c2485c51a50aaaa94fc61995e71bbee983a2ac3713831264adb47fb6bd1e058d5f004 0  a/b/0.txt
ecb4963e6992538d78509eb8fce31ab813301c1aa970f5741264c32cc8c4bec064befb298973688caf5504b6fe31bd16 192ae6e151961a7afe23d4b4d1decf671371add70ceaefaaf45df9c046471969d2129475686a9dd469c7c4f85a2a7259 4  a/b/c.txt
e7caec12a8cd2e05ddf97b8ecfb3111395c1cb91c01fde1f3cb656dfdbccf63a0be5262bb79a1ebd69eb3812dfe284f5 bc519cdfb458c4f9456ca8b1f1e7c3d78e5cf1a227ae0dcc1e7e0bb4a52bfba977c16d622d8d54e3bd4e456b97ab9546 6  a/c.txt
38b060a751ac96384cd9327eb1b1e36a21fdb71114be07434c0cc7bf63f6e1da274edebfe76f65fbd51ad2f14898b95b 0c63a75b845e4f7d01107d852e4c2485c51a50aaaa94fc61995e71bbee983a2ac3713831264adb47fb6bd1e058d5f004 0  a/d.txt
38b060a751ac96384cd9327eb1b1e36a21fdb71114be07434c0cc7bf63f6e1da274edebfe76f65fbd51ad2f14898b95b 0c63a75b845e4f7d01107d852e4c2485c51a50aaaa94fc61995e71bbee983a2ac3713831264adb47fb6bd1e058d5f004 0  empty/none.txt
3e543ad383a570baca1b1e64fa7425d1405a8c151d477b0e8e41c3028ffff41d3aa906030ee424014f08144d83e89903 a472be76ae1fa5512747cc9db7312fa6f19b92799e80220920f89c0d5fc2c5d3c4203bb7d26df6f1a9954efb9864aeaf 39  kit.hero
```
```sum of example/index/kit/1.0.0/list
sha384-02658d77ebfa433b7936f27996f5f7b70b1aee8cb83fb4bfc49185f0c0b355c43976d211afd02396296bc45af0d0d1c9 sha3-384-70077e442efa64837964d1b90f8b5231ab127993855dbbff485b9550fa1f14e98b8ea2949a1ddb54eb31cd4e125abb3e
```

## A stream

The files that stand in one folder are one stream; **a file at the version's root is a stream of its own**. A folder is
the text before a path's last `/`, so `a/` and `a/b/` are two. A stream is the bytes of its files, one after another, in
the listing's order, with nothing between them, compressed as **one gzip member** (RFC 1952). It holds no name and no size.

Its address is made of its files' own lines, their line feeds included: the first 64 digits of the SHA-384 of those lines
joined, cut after two, `<name>/_streams/<2>/<62>`. A folder no version changed keeps its address and is written once: **a
stream already published is kept, never written again**, since two compressors need not agree. A stream whose files are all
empty is written like any other, and a client may do without asking for it.

A reader stops at the first byte past the sum of the sizes, cuts the bytes at each size, and holds each file to its line
before it opens the next. It refuses a body that is no gzip, a wrong CRC or length, one that ends early, and any file whose
hashes are not its line's. Zeros or an empty member after the end hold nothing, and a writer writes neither.

In the example `a/` is `a/b.txt`, `a/c.txt`, `a/d.txt`, though `a/b/0.txt` and `a/b/c.txt` stand between them in the listing:
```hex of example/index/kit/_streams/60/4da9e37c40ee8c2dbd590def87a790e508c62ff53dd823195bfdce6cbeaa7d
1f8b08000000000002ffcbcf4be52ac9284a4de5020057f838250a000000
```

| the folder or root file | its address under `kit/_streams/` |
|---|---|
| `a/` | `60/4da9e37c40ee8c2dbd590def87a790e508c62ff53dd823195bfdce6cbeaa7d` |
| `a/b/` | `70/2b4241f006f63cc229f943347b0bdf607919c9f8615fff53528c8ff692a7ed` |
| `empty/`, no byte | `54/48f9f36ccf569b1f537e0668722345d576c2a7c1aae2642747704d6e230b7c` |
| `kit.hero` of 1.0.0 | `04/7abdd2bf790cfccd029cc2c15ba9a946fadf921419e60a10b1aa9e5f584a2b` |
| `kit.hero` of 1.1.0, the one stream it adds | `8b/6c2d87d293f2042d0dd6b62757f47af7011683bd08141af711a957cff90cd4` |

## The log

C2SP's `tlog-tiles`, a hash being the pair `SHA-384(x) || SHA3-384(x)`, 96 bytes: a leaf is the pair of `0x00` and the record,
a node of `0x01` and its two children, the root RFC 9162's. A bundle holds up to 256 records, each after its length in two
bytes, the higher first; `<N>` is in groups of three digits (`000`, `x001/000`), and the last bundle of a head of `S` records is
`.p/<S mod 256>` where that is not 0. `checkpoint` is a signed note (`signer/note.hero`) whose text is three lines: the origin,
the number of records, the base64 of the root. A client reads every record, computes the root again, and believes the records alone.

**A record** is one line of printable ASCII (bytes 32 to 126) ended by one line feed, 2 to 65,535 bytes, its words what stands
between its spaces. That much holds of every kind there will ever be: a log holding anything else is refused whole.

| kind | its own words | what it says |
|---|---|---|
| `name` | `<name> <publisher>` | who published the name first |
| `version` | `<name> <version> <sha384-...> <sha3-384-...>` | a version and its `sum`, for ever |
| `withdrawn` | `<name> <version>` | `add` skips it; `fetch` places it and says so; never taken back |
| `state` | `<YYYY-MM-DD>` | the day, in UTC, the head that first counts it was signed |

1. **The first word is the kind.** One a reader does not know is counted in the root and passed over.
2. **A kind's own words come first and never change; words after them are passed over.** A line of a known kind whose own words
   are missing or of another shape is passed over whole.
3. **A kind ending in `!` may not be passed over**, and its first word says what it stops: `<name>`, a package;
   `<name>@<version>`, one version of it; `*`, the whole index. A reader that does not know the kind refuses that, shows the record,
   says to update `heroes`, and goes on with everything else. A first word of no such shape, or none, stops the whole index.
4. **The first record holds**: a second `name` of one name, a second `version` of one name and version, says nothing. A
   withdrawal holds wherever it stands. The last `state` is the log's day.

A name is lowercase letters, digits and `_`, opening with a letter; a version three numbers joined by dots, none with a
leading zero, of at most nine digits each. **The publisher** is 1 to 128 bytes of printable ASCII with no space: a word chosen
once by who holds the name, the same for each name they hold. It is no forge's account and proves nothing by itself; a forge's
numeric id may stand after it one day, by rule 2 (that this is what the word is, a person confirms before the first head).
**A signer writes strictly**: only the four kinds, only their own words, a `name` before its first `version`, one `state` at the
end of what it appends, and nothing where nothing is new. It learns a kind before it signs a log that holds one.

```example/records.txt
name kit example-org
version kit 1.0.0 sha384-02658d77ebfa433b7936f27996f5f7b70b1aee8cb83fb4bfc49185f0c0b355c43976d211afd02396296bc45af0d0d1c9 sha3-384-70077e442efa64837964d1b90f8b5231ab127993855dbbff485b9550fa1f14e98b8ea2949a1ddb54eb31cd4e125abb3e
version kit 1.1.0 sha384-13cfdb1875949d01c2459a766db70d7308df49d0fb94555aba9ce137b7fb7965ddc007f84071aeb18eedf3f11f56e236 sha3-384-53c1f4abc1b6f0a2d7c06e4c3f1024b6c195d82b877a7872acabe0e142d09f28299a14ef184947446b9a05bfad7ce1ed
withdrawn kit 1.1.0
state 2026-12-24
```

```root of example/records.txt
ph8C2cIbs9kme4yCQQOVy6sOo4VB+FGvcC7BWd6uy7ejgT+g+SbuW7TGIvZQMe/PgYCYtFEAd1NYDRmk/u2tXy2ZHnVigdz0wELfHz+7nStmIWPFx7iFI+qSsH5U8Hy4
```

What a reader makes of a record, `S` standing for the `sum` above:
```records read
name kit example-org                 => name kit example-org
name kit example-org id=583231       => name kit example-org
name Kit example-org                 => passed over
name kit                             => passed over
version kit 1.0.0 S                  => version kit 1.0.0 S
version kit 1.0.0 S built=2026       => version kit 1.0.0 S
version kit 1.0 S                    => passed over
version kit 01.0.0 S                 => passed over
version kit 1.0.0 sha384-00          => passed over
withdrawn kit 1.1.0                  => withdrawn kit 1.1.0
withdrawn kit 1.1.0 because it lied  => withdrawn kit 1.1.0
withdrawn kit                        => passed over
state 2026-12-24                     => state 2026-12-24
state 2026-13-24                     => passed over
colour kit blue                      => passed over
Withdrawn kit 1.1.0                  => passed over
revoked! kit                         => stops kit
revoked! kit@1.1.0 by a court        => stops kit@1.1.0
withdrawn! kit@1.1.0                 => stops kit@1.1.0
closed! * https://heroes-lang.org    => stops *
closed!                              => stops *
closed! kit@latest                   => stops *
```

## The places of a version's bytes

`<name>/<version>/places`: unsigned, since the signed hashes judge whatever comes, so a lie in it costs time and never a wrong
byte. One place a line, asked in their order, the next on **any** failure, wrong bytes among them; after the last, the index's
own other addresses. No file, or no line a reader can use, reads as `here`. A line is judged as a record is by rules 1 and 2: a kind not
known, or known with words of another shape, is skipped, and words after a kind's own are passed over.

- `here`: the streams under the address this file was read from.
- `streams <address>`: the streams under another `https://` address laid out as this page says.
- `git <address> <tree> <commit>`: a public git's `https://` address; the hash of the **tree** of the folder holding the
  version's files, 40 or 64 lowercase hexadecimal digits; and the commit it was published from, for a person to read. The
  0.8.0 client asks for that tree whole, whatever part of the version it needs, in one `POST` of git's protocol version 2 to
  `<address>/git-upload-pack`, with no `git` and nothing of the person's, and holds every file to the listing. **Not every
  public forge serves it, and no git server need**: one that does not pass the protocol's version on answers `200` and nothing,
  and a repository standing on a static host refuses the `POST` (`501`); each is told, and the next place asked. Four forges
  were asked once each on 2026-12-25, for one folder and with no account. GitHub and Codeberg, at an address without `.git`,
  and GitLab, at one with it, gave every file, right to the byte; Azure DevOps answered `400` and *The Git protocol sent is
  not as expected (wants expected.)*, and gave none. GitLab at an address without `.git` was not asked.

**The generator asks before it writes a `git` line**, each version's git once, with the client's own reader: at the address
given, no `/` at its end, and where that does not give every file, with `.git` after it. The form that gave them is the one
written; where neither did, the file names `here` alone, and whoever publishes is told why.

```example/index/kit/1.0.0/places
here
git https://example.org/kit.git 8882c8402105d87193beb5811bcbf4a392f636eb cfcc288c87fe77be47d76b491e91bdf360d2346e
```

`compilers`: one line a release, `<release> checks` or `<release> refuses`, oldest first, read by the same two rules.

## The caps

| what | at most | who asks |
|---|---|---|
| one file; the sum of a version's sizes | 536,870,912 bytes each | generator, then client, before a byte is asked |
| a listing | 16,777,216 bytes | the same |
| a stream as served | 26,214,400 bytes, what the first host takes for one file | generator |
| `places`, `compilers` | 65,536 bytes, and 8 places used | client |
| `checkpoint` | 262,144 bytes | signer, client |
| what the first host serves | 20,000 files | uploader |

## The mirror

The same folder, byte for byte, is the root of branch `main` of `https://github.com/heroes-lang/index` (provisional: the name
is the author's to choose, and never moves). A client asks `<repository>.git/info/refs?service=git-upload-pack` for the branch's
commit, then `https://raw.githubusercontent.com/heroes-lang/index/<commit>/<path>`. The deployment writes the mirror first, reads it
back, and only then writes the first address; git must store every file as it stands, no line end turned.
