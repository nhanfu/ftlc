# ccsema lowering corpus (PLAN.md Tasks 2-5)

Each folder holds C inputs and the IR that `lower-ref` (rux/ccir-ref/lower-ref) prints for them, saved beside each
input as `NN_name.ir`. Files are ordered simplest first within each folder.

- `task2_integers/`: integer types, sizes, signedness, conversions and literal suffixes (Task 2).
- `task3_operators/`: unary and binary operators, comparisons, `&&`, `||`, `?:`, comma (Task 3).
- `task4_locals/`: local declarations, assignment, compound assignment, `++` and `--` (Task 4).
- `task5_control/`: `if`, loops, `break`, `continue`, `switch`, `goto`, `return` (Task 5).
- `task6_pointers/`: pointers, `&`, `*`, arrays, subscript, pointer arithmetic and comparisons (Task 6).
- `task8_globals/`: global variables, static locals, initializers and string literals (Task 8).
- `task9_functions/`: prototypes, function parameters, function pointers and variadic calls (Task 9).
- `task10_enum_typedef/`: enums, `typedef`, `const` and `volatile` (Task 10).
- `task11_floats/`: `float` and `double`, arithmetic and conversions (Task 11).
- `task_init/`: local and global initializer lists for arrays and structs, strings, designators and partial initializers.
- `task_headers/`: programs that include the C system headers (`stdio.h`, `stdlib.h`, `string.h`, `stdint.h`, `stddef.h`, `stdbool.h`, `ctype.h`, `math.h`); the run preprocesses them with `rux/pp` first, and their expected IR comes from lower-ref on the original source.

Every input defines a helper `f` that `main` calls. Lowering only prints functions reachable from `main`, so a
function that `main` does not call would be missing from the expected output.

## Check a port

```sh
sh rux/ccsema/corpus/run.sh PROGRAM                  # all inputs
sh rux/ccsema/corpus/run.sh PROGRAM task3_operators/*.c
MODE=stdin sh rux/ccsema/corpus/run.sh PROGRAM       # the port reads the C source on stdin
```

PROGRAM prints the IR on stdout and exits 0, or exits 3 if it does not support the input. Both sides go through
`renum.awk` (a copy of `/home/nhanjs/projects/ftlc-oc/_run/renum.awk`), which renumbers `%N` values in order of
first appearance in each function. Only the numbering is ignored. Block labels and everything else must match.

The summary line is `same=N different=N unsupported=N`. The exit status is 0 when nothing differs, 1 when a file
differs, and 3 when the only failures are unsupported inputs.

## Regenerate expected output

```sh
for f in rux/ccsema/corpus/task*/*.c; do /home/nhanjs/projects/ftlc-oc/_run/lower-ref "$f" > "${f%.c}.ir"; done
```
