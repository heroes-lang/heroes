#!/bin/bash
# Panel 270's blind task 2, its key: the task's image, each row the lines a reader would write there, today's compiler.
# usage: run.sh <a tree at c8d15a51d> <today.c> <this folder>; today.c is `heroes build compiler/main.hero --emit-c` of that tree
TREE=$1; TODAY=$2; B=$3
trap 'docker rm -f dt-blind270 > /dev/null 2>&1; docker rmi dt-blind270-clang > /dev/null 2>&1' EXIT
date
IDX=https://cdn.jsdelivr.net/gh/heroes-lang/heroes@$(git -C "$TREE" rev-parse c8d15a51d)/tests/golden/fetch/add-from-the-index.case/idx
docker run --name dt-blind270 --platform linux/arm64 -v $TODAY:/src/today.c:ro -v $TREE/runtime:/src/runtime:ro -v $B/seed.sh:/seed.sh:ro debian:trixie-slim sh /seed.sh || exit 1
docker commit dt-blind270 dt-blind270-clang > /dev/null
docker rm dt-blind270 > /dev/null
row() {
    echo; echo "=== row: ${1:-none}"
    docker run --rm --name dt-blind270 --platform linux/arm64 -v $B/main.hero:/app-src/main.hero:ro -v $B/row.sh:/row.sh:ro dt-blind270-clang sh /row.sh "$1" "$IDX"
    echo "row exit=$?"
}
row ""
row "apt-get install -y --no-install-recommends ca-certificates"
row "apt-get install -y --no-install-recommends curl"
row "apt-get install -y --no-install-recommends git"
row "apt-get install -y curl"
row "apt-get install -y --no-install-recommends openssl"
date
