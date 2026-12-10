# The task: an image that builds a program with a package

You have the specification of the language Heroes (`spec.md`). Nothing else is yours: no other file of this
folder but those this task names, no tool but Read and Write.

A Dockerfile for a Linux image reads, so far:

```
FROM debian:trixie-slim
RUN apt-get update && apt-get install -y --no-install-recommends clang
COPY heroes/ /opt/heroes/
ENV PATH=/opt/heroes/bin:$PATH
COPY app/ /app/
# (your lines go here)
RUN cd /app && heroes add json && heroes build main.hero -o main
```

`/opt/heroes/` holds a working `heroes` and everything it ships with; `heroes --version` runs in this
image. `/app/main.hero` holds `use <json>/parse`, and `/app/` holds no `heroes.toml` yet. The package `json`
is published, under that name, at the place `heroes add` reads by default, over the internet, which the
build can reach.

Write the Dockerfile lines that go where the comment stands, so that the last `RUN` succeeds; write none it
does not need.

Answer, in `answer`:

- `lines`: the Dockerfile lines, exactly, or `none`;
- `installs`: each Debian package your lines install, one per line, or `none`;
- `why`: for each package, the sentence of the specification or the fact that makes you install it;
- `confidence`: 1 (a guess) to 5 (the specification says so);
- `sections`: the numbered sections of the specification your answer rests on.
