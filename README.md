# Advent of Code

Solutions to [Advent of Code](https://adventofcode.com) in C.

## Layout

Each year is in a separate folder, as a self-contained codebase. The layout of
these folders is:

```
src/??.c        Solution files
src/main.c      Main solution runner
src/test.c      Smoke tests for arrays and sets
include/arr.c   A header to add definitions for an Array data structure
include/set.c   A header to add definitions for a Set data structure
include/aoh.c   The header file for the AOC library
lib/*.h         Single-file headers with the AOC library implementations
input/          Puzzle inputs (excluded from git)
build/          Build outputs (excluded from git)
```

## Getting puzzle input

Inputs are downloaded with `get_input.py` at the project root. This needs your
AoC session cookie:

1. Sign in at https://adventofcode.com in a browser, with any login method
2. Open the developer tools and copy the value of the `session` cookie
3. Save it to `.session` in the repo root (this file is excluded from git)

Sessions expire after approximately one month.
