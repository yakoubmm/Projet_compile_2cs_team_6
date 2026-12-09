# Course — Bison + Flex syntax parser (Person 4)

This bundle implements the **complete Bison grammar** from
"Grammaire du langage course (analyse syntaxique)", sections 2 and 3.
It is not the restricted 21-production SLR(1) grammar from section 5.

## Files

- `syntax.y`: complete Bison grammar, token declarations, precedence and parser driver.
- `lexic.l`: Flex scanner wired to the Bison-generated `syntax.tab.h`.
- `Makefile`: generation and compilation commands.
- `../../tests/programmes/exemple_complet.course`: example exercising declarations,
  sections, instructions, classify and expressions.
- `../../tests/programmes/exemple_sous_ensemble.course`: small subset example.

`tokens.h` is not included by the Flex scanner in this build. Bison's generated
`syntax.tab.h` defines the same token names and the `YYSTYPE` union. The explicit
token numbers in `syntax.y` preserve compatibility with Person 1's token codes
(258 through 312).

## Requirements

On Ubuntu/Debian:

```sh
sudo apt update
sudo apt install build-essential flex bison
```

## Build

Run from this directory:

```sh
make clean
make
```

The Bison command uses `-Wall -Wcounterexamples`; inspect its output. There
should be no shift/reduce or reduce/reduce conflicts. Do not hide conflicts with
`%expect`.

Generated files are:
- `syntax.tab.c`
- `syntax.tab.h`
- `lex.yy.c`
- executable `analyseur`

These generated files are build outputs; do not edit them manually.

## Run

```sh
./analyseur ../../tests/programmes/exemple_complet.course
./analyseur path/to/your_program.course
```

A valid source should end with:

```text
Syntax analysis successful: program accepted.
```

An invalid source returns a non-zero exit code and prints a syntax error with
the scanner's current line and column.

## Integration notes

1. The scanner includes `syntax.tab.h`; do not include `tokens.h` as well,
   because that would redefine token constants and `YYSTYPE`.
2. Keep the token names exactly as Person 1 defined them.
3. The scanner currently follows the supplied lexical behavior: overlong
   identifiers, oversized integers, and unclosed strings are reported but
   their tokens are still returned; unknown characters are reported and
   skipped. Person 5 can improve error propagation/recovery in the integration.
4. This parser performs syntax analysis only. Declaration existence, duplicate
   declarations, type compatibility, block-specific type restrictions, array
   bounds, `run` scope/definition, and increasing `classify` thresholds are
   semantic checks per the specification.
5. The grammar's `liste_instr` is non-empty, matching the source document.
   Each section and the main section therefore need at least one instruction.
6. `declarations` requires at least one declaration block and enforces the
   order `marks`, then `tps`, then `others`.

## Person 5 handoff

The parser interface is the normal Bison interface:
- scanner: `int yylex(void);`
- parser: `int yyparse(void);`
- error callback: `void yyerror(const char *message);`

Person 5 can extend `yyerror`, add `%locations` and scanner location updates,
or implement recovery with Bison's `error` token after coordinating the
desired error-reporting behavior. Avoid changing the token names or grammar
without coordinating with Person 4.

> **Done, 09/12/2026.** Person 5 has since applied five fixes to error
> reporting in `syntax.y` and `lexic.l`: end-of-file position, recovery with
> `error PVIRG` on `instr` and `declaration`, an honest final verdict that
> counts lexical errors, removal of the duplicated `syntax error:`, and
> unbuffered output so messages appear in order. **No grammar rule, token name
> or precedence was changed**, and Bison still reports **0 conflicts**. See
> [CORRECTIFS_P5.md](CORRECTIFS_P5.md) for the before/after measurements and
> the one side effect (two messages lose their `expecting ...` clause), and
> [TESTS.md](TESTS.md) for the 28-test suite.
