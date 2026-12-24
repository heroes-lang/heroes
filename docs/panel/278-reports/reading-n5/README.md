# The reading of the critic's N5 (ii), its result

How it is read and scored, and the rule written before any reader was launched, is
`docs/panel/278-briefs/reading-n5/README.md`. Six readers, three a folder, 2026-12-24: folder `b` held § 13 with
*"`tag uint8_t` is `unsigned char *`"*, folder `a` the same page without it, and nothing else differed (checked with
`diff`). The clause was priced at +13 vendored tokens.

| reader | clause | first parameter of the callback | right as written | first refusal |
|---|---|---|---|---|
| a1, a2, a3 | no | `cstr`, **refused** | no | `ffi_callback_type`, on it |
| b1, b2 | yes | a handle `tag uint8_t`, **accepted** after `lent` is deleted from `memchr`'s handle | no | `lent_shape`, fix *certain* |
| b3 | yes | the same, **accepted** after the array C only reads is given its `@` | no | `ffi_type` and `lent_shape`, no fix names it |

**The rule's answer**: three against none (0.05 by Fisher's one-sided test), so the clause enters § 13.

**What it does not carry.** None of the six programs was right as written, so the clause decides the type and does not
make the first try right. What stopped the three who had it is `lent` on a handle passed by value (two) and the array C
only reads (one). All six say in `context` that the repository's contract, a memory index and a git status had reached
them: a subagent is handed those, a session of the paid run is not. Both arms carry the same leak, so only the
difference between them is read. The scorer's repairs are three, and none touches the type that is asked about.

**The page they read is not the page that landed.** They read § 13 as it stood at 18:30, before the sentence on `ptr` left
the callback's paragraph for the parameter's and before four sentences were cut or reworded. `text-a.diff` and
`text-b.diff` go from the page as proposed (`sha256 dd5fccef…`) to the two they read (`7bafaee2…`, `30117306…`). The
clause itself is the same bytes in both. Nobody has read the page as proposed: that is unrun.

- `a1.md` to `b3.md`: each final message as it came, extracted from the transcript by a program and not retyped.
- `programs/`: the program each wrote, cut out by `score.sh`; `b1-repaired.hero` to `b3-repaired.hero`, the scorer's.
- `score.txt`: a row a program. `logs/`: the compiler's words for its three builds, the folder written `<reports>`.
