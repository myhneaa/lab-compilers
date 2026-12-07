# P1 – Lexical analyzer for C

A hand-written lexical analyzer driven by a **deterministic finite automaton (DFA)**:

- one final state per token type;
- *maximal munch*: characters are consumed until the automaton gets stuck,
  then it backtracks to the last final state it passed through
  (e.g. `1ep` -> `1`, `ep`);
- token values are indices into a string table (each distinct lexeme stored once);
- keywords are recognized via the identifier state plus a keyword table;
- whitespace and comments are skipped;
- on a lexical error, the position (line:column) is reported and analysis stops.

## Layout

```
include/   token.h, string_table.h, lexer.h
src/       string_table.cpp, lexer.cpp, main.cpp
docs/      DFA diagram
tests/
  inputs/    source files to tokenize
  expected/  expected outputs
  run_tests.sh
```

## Usage

```sh
make
./lexer <source_file> <output_file>
make test
```

## Sample output

```
keyword        - int
identifier     - main
separator      - (
...
```

---
The files in `tests/inputs/` (`p1.c`, `test_c1.txt`, `test_c2.txt`, `aici.txt`)
are provided from the course's lab materials.
