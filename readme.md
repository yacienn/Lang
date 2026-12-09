# LangSI2026 C Source

This folder contains the C implementation of the LangSI2026 teaching-language compiler. The lexer is written in Flex, the grammar is written in Bison, and the parser builds an AST that is checked semantically and executed by the C runtime.

## Requirements

- GCC (or a compatible C compiler)
- Flex
- Bison

The provided `src` folder does not include a Makefile or generated parser/lexer files. The commands below generate those files in a temporary `build` folder.

## Build

Run these commands from the directory that contains `src/`:

```sh
mkdir -p build
bison -d -o build/parser.tab.c src/parser/parser.y
flex -o build/lexer.yy.c src/lexer/lexer.l
gcc -std=c11 -D_POSIX_C_SOURCE=200809L -Ibuild \
  -Isrc/assignment -Isrc/ast -Isrc/condition -Isrc/declaration \
  -Isrc/errors -Isrc/expression -Isrc/loop -Isrc/operations \
  -Isrc/parser -Isrc/semantic -Isrc/symbol \
  build/parser.tab.c build/lexer.yy.c \
  src/assignment/assignment.c src/ast/ast.c \
  src/condition/condition.c src/declaration/declaration.c \
  src/errors/errors.c src/expression/expression.c \
  src/loop/loop.c src/main/main.c src/operations/operations.c \
  src/semantic/semantic.c src/symbol/symbol.c \
  -o compiler
```

By default, identifiers must start with an uppercase letter. To allow either case, add `-DIDF_ANY_START` to the GCC command.

## Run

Compile and execute a source file:

```sh
./compiler program.txt
```

Check a file without executing it:

```sh
./compiler --check program.txt
```

Without a file argument, the program opens its interactive console. Enter source code and finish with `End`, `END`, or `END.`. Enter `run` to compile without an end line, `cancel` to discard the current input, or `exit` to quit. `Read(...)` takes whitespace-separated values from standard input.

## Program Example

```text
Algorithme Action_Write;
Var
A, B, S : integer;
BEGIN
Read(A, B);
S <- A + B;
Write("The sum is: %d", S);
END.
```

The older form with `Import BIBSI.io;` and type-first declarations is also accepted. The import is optional.

## Supported Language

- Types: `int`/`integer`, `float`/`real`, `string`, and `bool`/`boolean`.
- Constants and initialized variables, such as `const int Limit <- 10;` and `int Count <- 0;`.
- One-dimensional numeric arrays, such as `int Values[8];`.
- Two-dimensional numeric matrices, such as `float Grid[3, 4];`. Indices start at zero: `Grid[row, column]`.
- Assignment with `<-`, the Unicode left arrow `←`, or the legacy `:=`. Equality comparisons accept both `=` and `==`.
- Arithmetic with unary signs and `+`, `-`, `*`, and `/`.
- `if` and `while` using brace blocks, plus algorithm-style `if ... then ... end if` and `while ... do ... end while` forms.
- Bounded loops using `for I = first to last do ... end for`. The loop variable must be a declared, modifiable `int`; the bounds must be integers.
- `Read(A, B);` for scalar input.
- `Write("format %d", A);`, `Write("literal");`, and `Write(A);`. The format markers are `%d`, `%f`, `%s`, and `%v`.
- `//` line comments and `/* ... */` block comments.

## Current Limits

- Conditions currently contain one comparison. Although `&&`, `||`, and `!` are tokenized, combined logical conditions are not implemented by the parser/runtime.
- Matrix and array elements must be numeric (`int` or `float`).
- `Read` reads one whitespace-delimited token per variable; a string read cannot contain spaces.
- `Write` accepts a literal, a scalar variable, or a format string followed by one scalar variable. It does not accept an arbitrary expression as its argument.
- Records, pointers, dynamic allocation, functions, and procedures are not implemented.

