# JSON Tree

JSON parser that prints the parse tree, in C.

A small, self-contained demo written in **pure C** — no external libraries,
just the standard library and POSIX. Part of the [Corg-Labs](https://github.com/Corg-Labs)
collection of single-file C programs.

---

## How It Works

1. A recursive-descent parser walks the JSON text
2. Objects, arrays, strings, numbers, booleans and null are handled
3. Nesting depth controls the indentation of the output
4. Array elements are printed with their index

---

## Build

```
gcc jsontree.c -o jsontree
```

## Run

```
./jsontree file.json   # or:  echo '<json>' | ./jsontree
```

## Controls

Pass a `.json` file as an argument, or pipe JSON on stdin.
