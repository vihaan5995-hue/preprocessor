# Welcome to the project
## preprocessor building from scratch.

1. Write main.c script which opens the input file from user(argv[1]) in read mode, then sent to a function called processor.

2. main passes two arguments `(in, stdout)`. `stdout` is a built in variable of type `FILE *` that already points at terminal so we do not need to open anything. The program always writes to `stdout`, the user can send that output to a file with shell redirection (`pp input1.c > output.c`). 

3. In func `processor(in,stdout)` reads the input file character by character with `fgetc` and writes each character to its output file (`out`, which is `stdout`) with `fputc`, until it reaches `EOF`

## Project structure

```
preprocessor/
├── src/
│   └── main.c        # program source
├── tests/
│   └── input1.c      # sample input files
├── .gitignore        # ignores *.exe and *.o
└── README.md
```

## Build

Requires `gcc`. From the project root:

```
gcc src/main.c -o pp
```

## Usage

```
pp <input_file>
```

Output goes to standard output. Errors and usage messages go to standard error, so redirecting the output does not capture them.

> On Windows PowerShell, run the program as `.\pp` instead of `pp`.

Print the result to the terminal:

```
pp tests/input1.c
```

Save the result to a file using shell redirection:

```
pp tests/input1.c > output.c
```

## How it works (Stage 1)

1. `main` takes the input file name from the command line (`argv[1]`), opens it in read mode with `fopen` as a `FILE *` named `in`, and exits with an error message if the file cannot be opened.

2. `main` calls `processor(in, stdout)`. `stdout` is a built-in `FILE *` that already points at the terminal, so nothing needs to be opened. The program always writes to `stdout`; the user decides where that goes with shell redirection (`>`).

3. `processor` reads the input one character at a time with `fgetc` and writes each character to its output file (`out`, which is `stdout`) with `fputc`, until it reaches `EOF`.

Core of the function:

```c
int processor(FILE *in, FILE *out)
{
    int ch;
    while ((ch = fgetc(in)) != EOF)
    {
        fputc(ch, out);
    }
    return 0;
}
```

## Concepts and techniques used

| Concept | Where it appears |
|---|---|
| Command-line arguments (`argc`, `argv`) | `main` reads the input file name and prints a usage message if it is missing |
| File I/O (`fopen`, `fgetc`, `fputc`, `fclose`) | Opening, reading and closing the input file |
| Error handling | `fopen` result checked for `NULL`; non-zero return from `main` on failure |
| Standard streams (`stdout`, `stderr`) | Output goes to `stdout`; errors go to `stderr` via `fprintf` |
| Shell redirection | `>` lets the user choose where `stdout` goes without changing the code |
| `int` for the character variable | `fgetc` can return any byte value plus `EOF` (-1), which a `char` cannot hold reliably |
| Function taking `FILE *` parameters | `processor` works on any input and output stream, so it can be reused for `#include` |

Planned for later stages: a state machine (comments and strings), a linked list (macro table), a stack (conditional nesting), and recursion (`#include`).

## Testing

Run these checks after building:

| Test | Command | Expected result |
|---|---|---|
| Normal file | `pp tests/input1.c` | Contents printed exactly as in the file |
| Missing file | `pp tests/doesnotexist.c` | Error message on stderr, exit code 1 |
| No argument | `pp` | Usage message on stderr, exit code 1 |

To check that the output is an exact copy of the input (Windows):

```
cmd /c ".\pp tests\input1.c > output.c"
fc.exe output.c tests\input1.c
```

`FC: no differences encountered` means the echo is exact. Delete `output.c` afterwards so it is not committed.