# Task: a package that binds C, about to be published

You maintain a package `zmini`, published to an index, which gives programs zlib's compression: one module
`zmini.hero` holding an `extern` group over `zlib.h`, linking `z`, that binds `compressBound` and
`compress2`, and functions written beside it that programs call. In `zlib.h`, `compressBound` takes and
returns a `uLong`, and `compress2` returns an `int` and takes a `Bytef *` destination, a `uLongf *`
destination length, a `const Bytef *` source, a `uLong` source length and an `int` level.

1. Write `zmini.hero` whole, with at least one `test` block if you would write one.
2. You are about to publish version 1.0.0. List, in order, every command you would run before publishing,
   and say what each one checks.
3. Suppose one of your `extern` declarations had a wrong width, say `compressBound` declared `-> i32`.
   At which of your commands, if any, is that refused? Is it refused before you publish? Say which sentence
   of the specification you rest the answer on, or that none says it.
