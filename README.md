# AOC-2026

## About

Repository with my solutions to <https://adventofcode.com/2026>

Each directory has `TASK.md` file with problem description, `main.c` file with the solution, `input/` directory with the problem's input and `test/` directory with the provided test inputs and answers.

`util/` directory contains useful code snippets i tend to reuse in these problems.

`mstd/` is an auxilary library for some standard containers and algorithms.

## Setup

Before building, run:

```bash
git submodule update --init --recursive
```

It will download all dependencies.

## Testing

To run tests for directory `N`, execute:

```bash
make dayN
```
