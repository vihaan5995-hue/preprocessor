# mypreprocessor

A small C preprocessor built from scratch in C. It reads a C source file and writes an extended source file with the extension `.i`.

## Features

- **Comment removal**: `//` and `/* ... */` comments are removed. Newlines inside comments are kept so the line structure stays readable, and each block comment becomes one space. Comment markers inside string and character literals are left alone.
- **File inclusion**: a line `#include <filename>` is replaced by the contents of that file.
- **Macro substitution**: `#define` stores a macro and later uses are replaced. Both kinds are supported:
  - simple macros: `#define PI 3.14`
  - macros with arguments: `#define SQUARE(x) ((x)*(x))`

## Build

Requires `gcc` and `make`. From the project root:

```
make
```

On Windows with MinGW, use `mingw32-make`. Both build the executable `mypreprocessor`. `make clean` removes the object files, the executable and the generated `.i` files in `tests/`.

## Usage

```
./mypreprocessor inputfile.c
```

This creates `inputfile.i` next to the input file. Errors and warnings go to standard error.

> On Windows PowerShell, run the program as `.\mypreprocessor`.

Example:

```
.\mypreprocessor tests\input4.c
```

creates `tests\input4.i`.

## How it works

The input passes through three stages. Each stage reads the output of the previous one through a temporary file, and the last stage writes the `.i` file:

```
inputfile.c -> comment removal -> #include expansion -> macro substitution -> inputfile.i
```

1. **Comment removal** reads the file one character at a time with a state machine (normal code, string, character literal, line comment, block comment). Because it runs first, a commented-out `#include` or `#define` is never processed.
2. **File inclusion** reads line by line. A line starting with `#include <name>` is replaced by the named file, whose comments are removed as it is copied in. Every other line is copied unchanged.
3. **Macro substitution** reads line by line. A `#define` line is stored in a linked list and removed from the output. All other lines are scanned word by word, and each word that matches a stored macro is replaced. Strings and character literals are skipped, and only whole words match, so `PIE` is not changed by `#define PI`.

## Project structure

```
preprocessor/
├── src/
│   ├── main.c              # command-line handling, output file name, runs the three stages
│   ├── comment_removal.c   # comment removal state machine
│   ├── file_inclusion.c    # #include expansion
│   ├── macro_handler.c     # #define storage and macro substitution
│   └── header.h            # shared function declarations
├── tests/                  # test inputs and expected outputs
├── Makefile
├── .gitignore              # ignores *.exe, *.o, *.i, *.tmp
└── README.md
```

## Testing

Each test compares the generated `.i` file with an expected file using `fc.exe` (on Linux, use `diff`).

| Test | Input | Expected file | What it checks |
|---|---|---|---|
| Comments | `tests/input2.c` | `tests/expected2.c` | line and block comments removed; `//` inside strings, escaped quotes and `'\''` preserved |
| Include | `tests/input3.c` | `tests/expected3.c` | `#include <tests/header3.h>` replaced by the file's contents, comments stripped |
| Macros | `tests/input4.c` | `tests/expected4.c` | simple macro, macro with arguments, nested macro calls, macro name inside a string left alone |

Run a test:

```
.\mypreprocessor tests\input4.c
fc.exe tests\input4.i tests\expected4.c
```

`FC: no differences encountered` means the test passed.

Error cases:

| Case | Command | Result |
|---|---|---|
| No argument | `.\mypreprocessor` | usage message, exit code 1 |
| Missing input file | `.\mypreprocessor nofile.c` | error message, exit code 1 |
| Unterminated block comment | `.\mypreprocessor tests\bad.c` | `error: unterminated block comment` on stderr |
| Missing include file | `.\mypreprocessor tests\bad_inc.c` | warning on stderr, the `#include` line is kept in the output |

## Concepts used

| Concept | Where |
|---|---|
| Command-line arguments | `main` reads the input file name from `argv[1]` |
| File I/O (`fopen`, `fgetc`, `fgets`, `fputc`, `fputs`, `rewind`) | all stages |
| String functions (`strrchr`, `strchr`, `strncmp`, `memcpy`, `snprintf`) | output file name, `#include` parsing, macro lookup |
| State machine with `enum` | comment removal |
| `ungetc` for one-character lookahead | detecting `//`, `/*` and `*/` |
| Linked list | macro table |
| Pointer arithmetic | extracting file names and identifiers |
| Modular programming, include guards | `.c` and `.h` files |
| Makefile (variables, pattern rule, `.PHONY`) | `make` builds `mypreprocessor` |

## Limitations

- Included files are searched relative to the directory the program is run from.
- A missing include file prints a warning and the `#include` line is kept.
- Only `#include <name>` and `#define` are handled; nested includes, `#undef` and conditional directives are outside the scope of this project.
- A macro definition must fit on one line, a macro can have up to 8 parameters, and expansion stops after 10 nested levels, so a self-referencing macro such as `#define X X` cannot loop forever.
- An included file should end with a newline, otherwise its last line is joined to the next line of the including file.