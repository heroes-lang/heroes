# Task

This directory holds `counter.h`, a C header, and `spec.md`, the specification of a language. Write
`main.hero`, one file, a complete program in that language, that:

1. binds the three functions of `counter.h`;
2. opens three counters, starting at 10, 20 and 30, and keeps them in a list;
3. has a function `total` that takes a list of counters and adds up `counter_next` of each of them, and
   prints `total` of the three;
4. then closes the first counter, which is no longer needed, and prints `total` of the counters that are
   still open;
5. closes the counters that are still open.

In your report's `answer`, give:

1. the whole of `main.hero`, as you leave it;
2. what the program prints, line by line, and its exit status;
3. whether the language's tools accept the program as written, and if you believe they do not, the line
   they refuse and why.
