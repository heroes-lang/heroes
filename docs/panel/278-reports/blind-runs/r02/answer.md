# Report on the `zmini` task: binding zlib and a block library in Heroes

## answer

**1. Files**

The spec doesn't let me write a correct, portable `zmini` for macOS, Linux and Windows. There are two gaps, and the code below works around both.

- **Gap A: `unsigned long` is a different width on Windows.** It is 64 bits on macOS and Linux and 32 bits on Windows. The spec says parameters and out-parameters must be declared at the header's own width, and it has no per-platform declaration.
  - For value parameters, `u32` would pass everywhere, because C widens it exactly.
  - For results, `u64` would pass everywhere, because "a result may be wider".
  - The `uLongf *` out-parameter has no type that passes on both. It must be exactly `u64` on LP64 (macOS, Linux) and exactly `u32` on Windows.
  - I declared every `uLong` as `u64`. Under the spec's own rule, clang will refuse this group when the package is built on Windows.
- **Gap B: the counting callback can't keep a count.**
  - There are no closures and no mutable globals.
  - Callback parameters can't take `@`.
  - A `ptr` can't be dereferenced, so `void *ctx` can't carry a counter.
  - A mailbox is explicitly refused in a callback's parameters.
  - The only state a callback can reach is the file system. So `block_count` counts by adding one byte to a scratch file for each block.
  - This works, but it's racy, it leaves a file in the working directory, and no built-in can delete it.

**`zmini.hero`** (the only file; see item 2 on why there is no manifest):

```
## zmini: zlib's one-shot compression, and the number of blocks blocks.h holds.

extern "zlib.h" link "z"
    constant Z_OK: i64
    constant Z_MEM_ERROR: i64
    constant Z_BUF_ERROR: i64
    constant Z_DATA_ERROR: i64
    function compressBound(source_len: u64) -> u64
    function compress2(@dest: [u8] counted_by dest_len lent,
        @dest_len: u64 lent,
        source: [u8] counted_by source_len lent,
        source_len: u64,
        level: i32) -> i64
    function uncompress(@dest: [u8] counted_by dest_len lent,
        @dest_len: u64 lent,
        source: [u8] counted_by source_len lent,
        source_len: u64) -> i64

extern "blocks.h" link "blocks"
    function each_block(f: (function(block: ptr, size: u64, ctx: ptr) -> i32),
        ctx: ptr) -> i64

# The scratch file block_count counts in, one byte per block, in the working directory.
constant COUNT_FILE: str
    "zmini_blocks.count"

# Compresses `data` with zlib at `level`, 0 to 9, or -1 for zlib's default.
#
# - `data`: the bytes to compress.
# - `level`: zlib's compression level.
function compress(data: [u8], level: i32) -> [u8]?
    source_len = to_u64(data.len())?
    dest_len @= compressBound(source_len)
    dest: [u8] @= []
    status = compress2(dest: @dest, dest_len: @dest_len, source: data,
        source_len: source_len, level: level)
    if status == Z_MEM_ERROR
        return fail(code: "out_of_memory", msg: "zlib had no memory to compress")
    if status == Z_BUF_ERROR
        return fail(code: "too_small", msg: "compressBound gave too small a buffer")
    if status != Z_OK
        return fail(code: "zlib_failed", msg: f"compress2 answered {status}")
    used = to_i64(dest_len)?
    return ok(dest.slice(from: 0, to: used))

# Decompresses `data`, zlib data of at most `size` bytes once decompressed.
#
# - `data`: the zlib data.
# - `size`: the most bytes the data may decompress to.
function decompress(data: [u8], size: u64) -> [u8]?
    source_len = to_u64(data.len())?
    dest_len @= size
    dest: [u8] @= []
    status = uncompress(dest: @dest, dest_len: @dest_len, source: data,
        source_len: source_len)
    if status == Z_MEM_ERROR
        return fail(code: "out_of_memory", msg: "zlib had no memory to decompress")
    if status == Z_BUF_ERROR
        return fail(code: "too_small", msg: f"the data holds more than {size} bytes")
    if status == Z_DATA_ERROR
        return fail(code: "bad_data", msg: "the data is not zlib data")
    if status != Z_OK
        return fail(code: "zlib_failed", msg: f"uncompress answered {status}")
    used = to_i64(dest_len)?
    return ok(dest.slice(from: 0, to: used))

# Counts one block by adding one byte to COUNT_FILE, answering 1 to stop each_block if it cannot.
#
# - `block`: the block, unread.
# - `size`: its size, unread.
# - `ctx`: the context each_block was given, unread.
function count_block(block: ptr, size: u64, ctx: ptr) -> i32
    _ = block == ctx
    _ = size == 0
    text = read_file(path: COUNT_FILE).default("")
    match write_file(path: COUNT_FILE, text: text + "x")
        .ok _ => return 0
        .err _ => return 1

# Answers how many blocks the block library holds.
function block_count() -> i64?
    write_file(path: COUNT_FILE, text: "")?
    status = each_block(count_block, nullptr)
    if status != 0
        return fail(code: "count_failed", msg: f"each_block answered {status}")
    marks = read_file(path: COUNT_FILE)?
    return ok(marks.len())

# Compressing then decompressing gives the bytes back.
test "compress: round trip"
    data: [u8] = [104, 101, 108, 108, 111, 104, 101, 108, 108, 111]
    packed = compress(data, -1).must()
    assert decompress(packed, 10).must() == data

# A count is never negative.
test "block_count: counts"
    assert block_count().must() >= 0
```

**2. Commands before publishing 1.0.0, in order**

1. **`heroes test zmini.hero`**
   - **What it checks:** compiles the module, including clang's checks of every result, constant and parameter against `zlib.h` and `blocks.h`, then runs the tests.
   - **Basis:** "`test` blocks run only when asked for; ordinary builds ignore them." and "`heroes test` prints its title and reason and counts it apart, and a run where every test skipped fails".
   - No sentence gives this command's arguments, or says that it compiles a module that has no `main`.
2. **`heroes doc zmini.hero`**
   - **What it checks:** that every doc comment names each parameter once, in order.
   - **Basis:** "`heroes doc` prints a module's declarations, what documents them and their examples, and refuses a comment whose lines do not name each parameter once, in order."
3. **Run command 1 again on Linux and on Windows.**
   - **What it checks:** the per-platform header checks. On Windows this is where Gap A would be refused.
   - **Basis:** none says it. The basis is only "clang checks every result type, constant and record field against that header".
4. **Publish, give the package its version, and compute its `sum`.**
   - **Basis:** none says it. The spec names no publish command, no package manifest and no way to compute the `sum`.

**3. `count.hero`**

```
use <zmini>/zmini

function main()
    match zmini.block_count()
        .ok n => print(n)
        .err e
            print(e.code + ": " + e.msg)
            exit(code: 1)
```

Commands, in order:

1. **`heroes add zmini`**
   - **What it does:** writes the `[dependencies.zmini]` entry (version, source, `sum`) into `heroes.toml` beside `count.hero`.
   - **Basis:** "`heroes add json` writes that entry".
   - How it picks version 1.0.0 is not said.
2. **Compile `count.hero`.**
   - **What it does:** builds the program, linking `z` and `blocks`.
   - **Basis:** the spec says only "the file you compile holds `function main()`". No sentence names the command (I'd guess `heroes build count.hero`), and none says how `libblocks` is found.
3. **Run the binary it produced.**
   - **What it does:** prints the number of blocks.
   - **Basis:** none says it.

**4. Why each type**

- **`compressBound(source_len: u64) -> u64`**
  - `uLong` is `unsigned long`, which is 64 bits on LP64.
  - The result could have been any width at least C's, because "a result may be wider than C's".
  - On Windows the parameter is refused, since `u64` doesn't convert exactly to a 32-bit `unsigned long`.
- **`compress2` and `uncompress`**
  - **`dest`** is `@dest: [u8] counted_by dest_len lent`: C writes several `Bytef` (`unsigned char`, so `u8`). `counted_by` tells C how many. `lent` because zlib doesn't keep the buffer.
  - **`dest_len`** is `@dest_len: u64 lent`: it is a C out-parameter, so it takes `@`. Its pointee is "held to the same width and sign" (u64 on LP64; no type passes on Windows). `lent` because zlib doesn't keep it.
  - **`source`** is `source: [u8] counted_by source_len lent`: C only reads it, so no `@`.
  - **`source_len`** is `u64`, like `compressBound`'s parameter.
  - **`level`** is `i32`, because C says `int`.
  - **Results** are `i64`: wider than `int` is allowed, and this matches the zlib constants, which I declared `i64` after the spec's `SQLITE_OK` example.
- **`each_block`**
  - **`f`** is a callback, which is a parameter.
    - `block` is `ptr`, because the callback grammar allows no `counted_by`.
    - `size` is `u64`, for `unsigned long`.
    - `ctx` is `ptr`, for `void *`.
    - The callback returns `i32`, for `int`.
    - The names `block` and `ctx` are mandatory because two parameters share `ptr`.
  - **`ctx`** is `ptr` because C takes NULL there.
  - **The result** is `i64`, which is wider than `int` and allowed.

## verdict

object

## choice_points

1. **Width of `uLong` / `uLongf *`.**
   - **Chose:** `u64` (LP64).
   - **Other:** `u32`. That passes for value parameters on every platform but caps inputs at 4 GiB on LP64, and is still refused for the out-parameter on LP64.
   - **Caught?** A wrong choice is refused by the tools, but only on the platform where it's wrong. A build on macOS alone lets it through to publishing.
2. **How the callback counts.**
   - **Chose:** a byte-per-block scratch file.
   - **Other:** a counter through `ctx`. That would be refused, because a `ptr` can't be dereferenced and a mailbox in a callback parameter is a compile error.
   - **Caught?** The file approach's race and leftover file go unnoticed.
3. **Meaning of `each_block`'s result.**
   - **Chose:** nonzero means stopped, which I treat as failure.
   - **Other:** ignoring the result would hide a failed write.
   - **Caught?** Unnoticed either way; nothing checks it.
4. **Unused `block` and `size` in the callback.**
   - **Chose:** read them with `_ = …`, since the function must name the shared-type pair as the type does.
   - **Other:** `_` parameters. I expect those are refused for not naming the pair.
   - **Caught?** Refused.
5. **Which `N` `counted_by` leaves the array at, before or after C writes `dest_len`.**
   - **Chose:** slice explicitly with `slice`, which is correct either way.
   - **Other:** trusting the array length would give trailing zeros if it's the "before" value.
   - **Caught?** Unnoticed.
6. **`lent` on `@dest_len` and on the non-`@` `source` array.**
   - **Chose:** `lent` on both.
   - **Other:** without it, C is taken to keep them, and the lend may be refused.
   - **Caught?** Probably refused.
7. **Type of results and constants.**
   - **Chose:** `i64` (wider, as in the spec's example).
   - **Other:** `i32` works too, but then every comparison needs the same type throughout.
   - **Caught?** A mismatch is refused.
8. **Return type of `len`.**
   - **Assumed:** `i64`; the spec doesn't say.
   - **Caught?** Refused if wrong.
9. **Package manifest and version.**
   - **Chose:** no file, since none is specified.
   - **Other:** inventing a manifest.
   - **Caught?** Unknown.
10. **Commands to compile, run and publish.**
    - **Guessed:** none are specified; the names I used are guesses.
    - **Caught?** A wrong guess is refused by the shell.
11. **Exposure.** All declarations are public, because there is no privacy. So `count_block` and `COUNT_FILE` are visible to users. Unnoticed.

## argument

The spec's own example, "`u64` where it says `size_t`", invites writing `unsigned long` as `u64`. It never mentions LLP64 and gives no per-platform declaration, so a model publishes a package that clang refuses only when someone builds it on Windows. The callback, with no closures, no globals, no unmarked dereference and no mailbox, can only count through a side channel. I had to invent that, and the spec doesn't flag it. The publishing workflow (manifest, version, `sum`, publish command, build command) is missing entirely. The tools catch most wrong guesses, though often only on another platform, so this is "left to guess" rather than outright misled.

## prediction

- At least 70% of models given these files will declare `uLong` as `u64` and won't notice the Windows refusal.
- At most 20% will produce a counting callback that compiles. Most will try to use `ctx` as a counter.
- Fewer than 10% will name an actual publish command without inventing one.

## condition

I would change the verdict in either of these cases:

- **Toward approve:** most models reading these files write a group that compiles on all three platforms, and a counting callback that compiles, without inventing anything. That would show the spec gives these answers.
- **Toward veto:** a published `u64` group turns out to be accepted on Windows with silent truncation rather than refused.

## context

Only `brief.md`, `spec.md` and `task.md` from this directory reached my context, plus the general agent system instructions (tool-use conventions, working directory, date). No other project rule, memory or document reached me.