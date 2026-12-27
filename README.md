# SLOC — Source Lines of Code Counter for C/C++

A **C++17** command-line (CLI) tool for analyzing and counting source code metrics in **C** and **C++** projects. It classifies every line into executable source lines of code (SLOC), regular comments, Doxygen documentation comments, and blank lines, outputting a formatted table with counts, percentages, and totals.

## Features

- **C and C++ support:** recognizes `.c`, `.cpp`, `.h`, and `.hpp` extensions (case-insensitive for uppercase/lowercase).
- **Flexible input:** accepts single files, multiple files, directories, or any combination of both.
- **Recursive scanning (`-r`):** traverses subdirectories automatically to analyze full codebases.
- **Finite State Machine (FSM) lexical analysis:** accurately handles tricky C/C++ syntax edge cases, including:
  - Single-line (`//`) and block (`/* ... */`) comments, including backslash (`\`) line continuations.
  - **Doxygen** documentation comments (`///`, `//!`, `/** ... */`, `/*! ... */`) counted separately from regular comments.
  - Comment delimiters inside string literals (ignored as comments).
  - Multi-line strings with `\` and C++ raw string literals (`R"(...)"`).
  - Mixed lines containing both code and comments (counted in both categories).
- **Customizable sorting:** sorts the output table in ascending (`-s`) or descending (`-S`) order by any metric while preserving relative order on ties (`std::stable_sort`).
- **Formatted report:** dynamically adjusts the filename column width, displays per-file percentages, and includes a summary row (`SUM`) when multiple files are processed.

## Project Structure

```text
.
├── CMakeLists.txt
├── LICENSE
├── README.md
└── src/
    ├── main.cpp          # CLI parsing, directory traversal, sorting, and tabular output
    └── states/
        ├── FSM.hpp       # State, input event, and state machine interface definitions
        └── FSM.cpp       # State transition logic and per-line counting rules
```

## Prerequisites

- A **C++17**-compatible compiler (e.g., `g++` or `clang++`, required for `std::filesystem`).
- **CMake 3.28.3+** (optional, for automated builds).

## Building

### Using CMake

```bash
cmake -S . -B build
cmake --build build
```

The compiled binary will be placed at `build/sloc`.

### Direct compilation with `g++`

```bash
g++ -std=c++17 -Wall -pedantic src/main.cpp -o sloc
```

## Usage

```bash
./sloc [-h | --help] [-r] [(-s | -S) f|t|c|d|b|s|a] <file | directory> ...
```

### Options

| Option | Description |
| :--- | :--- |
| `-h`, `--help` | Displays the usage manual. |
| `-r` | Recursively searches for supported files inside the provided directories. |
| `-s <field>` | Sorts the table in **ascending** order by the selected field. |
| `-S <field>` | Sorts the table in **descending** order by the selected field. |

### Sort Fields

| Key | Criterion |
| :--- | :--- |
| `f` | Filename / path |
| `t` | File type / language |
| `c` | Regular comment lines |
| `d` | Doxygen doc comment lines |
| `b` | Blank lines |
| `s` | Source lines of code (SLOC) |
| `a` | Total number of lines |

### Examples

Analyze a single file:

```bash
./sloc src/main.cpp
```

Recursively analyze all files in `src/`, sorted from most to fewest lines of code:

```bash
./sloc -r -S s src/
```

Combine files and directories, sorted alphabetically by filename:

```bash
./sloc -s f src/main.cpp src/states/
```

### Sample Output

```text
Files processed: 3
--------------------------------------------------------------------------------------------------
Filename         Language        Comments     Doc Comments Blank        Code         # of lines
--------------------------------------------------------------------------------------------------
core/main.cpp    C++             11 (16.4%)   32 (47.8%)   7 (10.4%)    17 (25.4%)   64      
core/cowsay.h    C/C++ header    29 (13.9%)   64 (30.6%)   20 (9.6%)    96 (45.9%)   166     
core/cowsay.cpp  C++             142 (27.3%)  23 (4.4%)    26 (5.0%)    330 (63.3%)  465     
--------------------------------------------------------------------------------------------------
SUM                              182          119          53           443          695     
--------------------------------------------------------------------------------------------------
```

## Parsing Architecture (FSM)

Rather than relying on fragile regular expressions to detect comments, `sloc` scans each file character by character using a 16-state **Finite State Machine** (`FSM`) covering states such as `CODE`, `STRING`, `STRING_NL`, `RAW_STRING`, `LINE_COMMENT`, `LINE_DOXY`, `COMMENT_BLOCK`, and `DOXY_BLOCK`. On every newline (`\n`), `render()` consolidates the active line flags and updates the counters before advancing to the next line.

## Authors

- **Gabriel José de Brito Turolla Fernandes** — [GitHub](https://github.com/Turolla-cs) · [LinkedIn](https://www.google.com/search?q=https%3A%2F%2Fwww.linkedin.com%2Fin%2Fgabriel-turolla)
- **Olavo Henrique Duarte Gomes** — [GitHub](https://github.com/OlavoGomes) · [LinkedIn](https://www.google.com/search?q=https%3A%2F%2Fwww.linkedin.com%2Fin%2Folavogomesdev)
