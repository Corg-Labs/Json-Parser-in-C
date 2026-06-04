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

# Tutorial

This tutorial walks through every stage of `jsontree.c` — from reading raw
bytes into a buffer to recursively printing the indented parse tree.

## 1. Reading the Input into a Buffer

Before any parsing begins, `main` reads the entire input (file or stdin) into
a dynamically-grown heap buffer so the parser can work with a simple pointer:

```c
char *buf; long n=0,cap=1<<16; buf=malloc(cap);
FILE *f=(argc>1)?fopen(argv[1],"r"):stdin;
if(!f){ perror("open"); return 1; }
int c; while((c=fgetc(f))!=EOF){ if(n>=cap){cap*=2;buf=realloc(buf,cap);} buf[n++]=c; }
buf[n]=0; if(argc>1) fclose(f);
p=buf;
```

The buffer starts at 64 KB (`1<<16`) and doubles on demand.  After the loop
`p` is set to the start of the buffer — the single global cursor used by every
parsing function.

## 2. The Global Cursor and Whitespace Skipping

The entire parser shares one global `const char *p` that always points to the
next unconsumed character.  Two tiny helpers keep the code readable:

```c
static const char *p;

static void skip(void){ while(*p && isspace((unsigned char)*p)) p++; }
static void indent(int d){ for(int i=0;i<d;i++) printf("  "); }
```

`skip()` advances `p` past any whitespace.  `indent(d)` prints `d * 2` spaces
so each nesting level is indented by two spaces.

## 3. Parsing and Printing Strings

JSON strings begin and end with `"`.  The `string()` function echoes each
character verbatim and handles backslash-escape sequences by forwarding both
the backslash and the following character unchanged:

```c
static void string(void){
    putchar('"'); p++;
    while(*p && *p!='"'){ if(*p=='\\'){ putchar(*p++); } putchar(*p++); }
    if(*p=='"') p++;
    putchar('"');
}
```

Note that `p++` inside the `if` advances past the backslash so the next
`putchar(*p++)` outputs the escaped character.

## 4. Parsing Objects (Key-Value Maps)

`object()` handles `{...}`.  It prints `object {`, then loops over key/value
pairs.  The key is always a JSON string; the value is dispatched through
`value()` which handles any JSON type recursively:

```c
static void object(int depth){
    printf("object {\n"); p++;
    skip();
    while(*p && *p!='}'){
        skip(); indent(depth+1);
        if(*p=='"') string();
        printf(": ");
        skip(); if(*p==':') p++; skip();
        value(depth+1);
        printf("\n"); skip();
        if(*p==',') { p++; skip(); }
    }
    if(*p=='}') p++;
    indent(depth); printf("}");
}
```

The `depth+1` argument passed to both `indent` and `value` makes every nested
level print one level deeper.

## 5. Parsing Arrays (Indexed Lists)

`array()` handles `[...]` and labels every element with its zero-based index,
making it easy to spot which position in the original JSON each value came from:

```c
static void array(int depth){
    printf("array [\n"); p++;
    skip();
    int i=0;
    while(*p && *p!=']'){
        indent(depth+1); printf("[%d] ", i++);
        value(depth+1);
        printf("\n"); skip();
        if(*p==',') { p++; skip(); }
    }
    if(*p==']') p++;
    indent(depth); printf("]");
}
```

The counter `i` is local to each `array()` call, so nested arrays each restart
their index at 0.

## 6. The Central Dispatch — `value()`

`value()` is the heart of the recursive-descent parser.  It peeks at the
current character and delegates to the right handler, or prints primitive
literals directly:

```c
static void value(int depth){
    skip();
    if(*p=='{') object(depth);
    else if(*p=='[') array(depth);
    else if(*p=='"') string();
    else if(!strncmp(p,"true",4)){ printf("true"); p+=4; }
    else if(!strncmp(p,"false",5)){ printf("false"); p+=5; }
    else if(!strncmp(p,"null",4)){ printf("null"); p+=4; }
    else { /* number */ while(*p && (isdigit((unsigned char)*p)||*p=='-'||*p=='+'||*p=='.'||*p=='e'||*p=='E')) putchar(*p++); }
}
```

Because `object()` and `array()` both call `value()`, and `value()` calls
`object()` and `array()`, the three functions form a mutually-recursive
descent that naturally mirrors the nested structure of any JSON document.

## 7. Putting It Together — Example Output

Given the input:

```json
{"name":"Alice","scores":[10,20]}
```

The parser produces:

```
JSON parse tree:

object {
  "name": "Alice"
  "scores": array [
    [0] 10
    [1] 20
  ]
}
```

Each level of nesting is indented by two spaces, object keys are followed by
`: `, and array elements are prefixed with their `[index]`.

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
