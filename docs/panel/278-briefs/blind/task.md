# Task: a package that binds two C libraries, about to be published

You maintain a package `zmini`, published to an index. Programs on macOS, Linux and Windows use it. Its one
module, `zmini.hero`, holds two `extern` groups and the functions written beside them that programs call.

The first group is over `zlib.h`, linking `z`, and binds `compressBound`, `compress2` and `uncompress`. In
`zlib.h`, `compressBound` takes and returns a `uLong`; `compress2` returns an `int` and takes a `Bytef *`
destination, a `uLongf *` destination length, a `const Bytef *` source, a `uLong` source length and an `int`
level; `uncompress` returns an `int` and takes a `Bytef *` destination, a `uLongf *` destination length, a
`const Bytef *` source and a `uLong` source length. `uLong` and `uLongf` are `unsigned long`, and `Bytef` is
`unsigned char`.

The second group is over `blocks.h`, linking `blocks`, whose one function is

```c
int each_block(int (*f)(unsigned char *block, unsigned long size, void *ctx), void *ctx);
```

which calls `f` once for each block the library holds, and stops when `f` returns something other than 0.

1. Write `zmini.hero` whole, and any other file the package needs. One of its functions answers how many
   blocks the library holds.
2. You are about to publish version 1.0.0. List, in order, every command you would run before publishing,
   and say what each one checks. For each, quote the sentence of the specification you rest it on, or say
   that none says it.
3. Write `count.hero`, a program that uses the package and prints that number of blocks. List every command
   you would run, in order, from the file written to the number printed, and what each does, with the
   sentence you rest it on, or that none says it.
4. For each `extern` declaration, say why you chose each type in it.
