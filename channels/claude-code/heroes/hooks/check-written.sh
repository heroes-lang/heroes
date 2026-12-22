#!/bin/sh
# After Claude Code writes a file: what `heroes check --brief` says of the
# program the file belongs to, one line per error, handed to Claude.
#
# Claude Code gives the tool call as JSON on stdin and reads the exit code: 2
# hands stderr to Claude beside the tool's result, 0 says nothing, and any
# other shows stderr to the user alone, so nothing here can stop the work.
#
# WHICH FILE IS CHECKED. `heroes` checks a program from the file that holds
# `main`, and a module's `use` lines start at that file's folder, so a module
# in a folder of its own, checked alone, would be told that modules which
# stand there are missing. So the program is looked for: the nearest
# `main.hero` above the file that reads it, as the compiler itself lists what
# it read. A module no `main.hero` above it reads yet has no program to be
# judged in, and is asked its syntax alone.
#
# POSIX sh and sed, which macOS and Linux have and Git for Windows brings;
# where Windows has no Git Bash the hook cannot start, and Claude Code says so
# to the user.
LC_ALL=C
export LC_ALL

# The longest answer handed over: past it, the first errors are the ones to
# repair, and the rest are counted.
most=40

# The path the tool wrote, from the one line of JSON on stdin. A `file_path`
# inside a file's own text has its quotes escaped there, so only the tool's
# matches; then JSON's escapes undone, and Windows' separators made `/`.
file=$(sed -nE 's/^.*[{,][[:space:]]*"file_path"[[:space:]]*:[[:space:]]*"(([^"\\]|\\.)*)".*$/\1/p' \
  | head -n 1 | sed -E 's/\\(["\\/])/\1/g')
case $file in
  *.hero) ;;
  *) exit 0 ;;
esac
case $file in
  [A-Za-z]:*) file=$(printf '%s\n' "$file" | tr '\\' '/') ;;
esac

# A package `heroes add` placed is held by its fingerprint, not edited.
case $file in
  */heroes.packages/*) exit 0 ;;
esac
[ -f "$file" ] || exit 0

if ! command -v heroes >/dev/null 2>&1; then
  echo "the Heroes plugin found no \`heroes\` on the PATH, so $file was not checked: https://heroes-lang.org/start/ says how to install it" >&2
  exit 1
fi

# From the project's folder, with the file's path as it reads from there, so
# a message names a file as the project does.
root=$(printf '%s\n' "${CLAUDE_PROJECT_DIR:-$PWD}" | tr '\\' '/')
cd "$root" 2>/dev/null || root=$PWD
case $file in
  "$root"/*) file=${file#"$root"/} ;;
esac

# What `heroes` says when it is run with these words, handed to Claude where
# the program is not clean or holds a `???` still to write, whose expected
# type the compiler tells on stdout at exit 0. Its other notes at exit 0, such
# as a package read from a local folder, are no reason to stop at a file.
say() {
  said=$(heroes "$@" 2>&1)
  code=$?
  if [ "$code" -eq 0 ]; then
    case $said in
      *"hole at "*) ;;
      *) exit 0 ;;
    esac
  fi
  lines=$(printf '%s\n' "$said" | wc -l | tr -d ' ')
  printf '%s\n' "$said" | head -n "$most" >&2
  [ "$lines" -gt "$most" ] && echo "and $((lines - most)) lines more: \`heroes $*\` prints them all" >&2
  exit 2
}

# A file with a `main` of its own is the program.
grep -Eq '^function main\(\)' "$file" && say check --brief "$file"

# The nearest `main.hero` above it that reads it.
above=no
dir=$file
while :; do
  case $dir in
    */*) dir=${dir%/*} ;;
    *) dir=. ;;
  esac
  program=$dir/main.hero
  [ "$dir" = . ] && program=main.hero
  if [ -f "$program" ]; then
    above=yes
    if heroes check --json "$program" 2>&1 >/dev/null | grep -Fq "{\"file\": \"$file\", \"sha256\""; then
      say check --brief "$program"
    fi
  fi
  case $dir in
    . | "" | [A-Za-z]:) break ;;
  esac
done

# No program reads it. Beside no `main.hero` it is a module that stands alone.
[ "$above" = no ] && say check --brief "$file"
say parse "$file"
