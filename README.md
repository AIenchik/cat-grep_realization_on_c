# Unix Cat & Grep Utilities

![Language](https://img.shields.io/badge/Language-C-blue)
![POSIX](https://img.shields.io/badge/POSIX-Compatible-green)
![Build](https://img.shields.io/badge/Build-Makefile-orange)

Educational implementations of the Unix **cat** and **grep** utilities written in **C**.

The project reproduces the behavior of the original GNU utilities and demonstrates command-line argument parsing, file processing, POSIX regular expressions, and automated testing.

---

## Features

### s21_cat

Implemented options:

| Flag | Description |
|------|-------------|
| `-b` | Number non-empty output lines |
| `-e` | Display `$` at the end of each line and enable non-printing characters |
| `-n` | Number all output lines |
| `-s` | Suppress repeated empty output lines |
| `-t` | Display tabs as `^I` and enable non-printing characters |
| `-v` | Display non-printing characters |

---

### s21_grep

Implemented options:

| Flag | Description |
|------|-------------|
| `-e` | Specify a search pattern |
| `-i` | Ignore case distinctions |
| `-v` | Invert the sense of matching |
| `-c` | Print only the count of matching lines |
| `-l` | Print only names of files with matches |
| `-n` | Prefix each matching line with its line number |

The implementation uses the POSIX `regex.h` library for regular expression matching.

---

## Project Structure

```text
.
├── cat
│   ├── .clang-format
│   ├── Makefile
│   ├── s21_cat.c
│   ├── s21_cat.h
│   ├── test_cat.sh
│   └── test*.txt
│
├── grep
│   ├── .clang-format
│   ├── Makefile
│   ├── s21_grep.c
│   ├── s21_grep.h
│   ├── grep_tests.sh
│   └── test*.txt
│
└── README.md
```

---

## Build

Build each utility separately.

### s21_cat

```bash
cd cat
make
```

### s21_grep

```bash
cd grep
make
```

---

## Usage

### s21_cat

```bash
./s21_cat -n test1.txt
```

```bash
./s21_cat -b test1.txt test2.txt
```

### s21_grep

```bash
./s21_grep "hello" test1.txt
```

```bash
./s21_grep -in "error" test1.txt
```

---

## Testing

Each utility includes an automated shell script that compares the output of the implementation with the original GNU utility.

### cat

```bash
./test_cat.sh
```

### grep

```bash
./grep_tests.sh
```

---

## Technologies

- C
- POSIX API
- GNU Make
- POSIX Regular Expressions (`regex.h`)
- `getopt()` for command-line argument parsing
- Shell scripting

---

## Learning Outcomes

This project helped me gain practical experience with:

- File processing in C
- Command-line argument parsing
- Regular expressions
- Dynamic memory management
- Modular program design
- Automated testing with shell scripts
- Reproducing the behavior of real Unix utilities
