# fold_constant_branches: unresolved cases

The port reads the plain-format IR text. The plain text prints constants inline and hides the Const
instructions, so whether a block is "Br-only" (FTLC's `insts.size() == 1`) can depend on a hidden Const that
the text does not show. The port exits 3 in those cases instead of guessing. Both cases below are refusals,
not wrong output.

## 1. Ret-to-the-same-constant arms (tests/14_switch_same_succ.c, function f)

Minimal C:

    int f(int x) {
      switch (x) {
        case 1: return 7;
        case 2: return 7;
        default: return 7;
      }
    }

- Without IRREF_PREP, FTLC keeps the Switch (each Ret block holds its own `Const #7`, so `insts.size() == 2`).
  The port exits 3 (`ret_same` returns -1 because the two `Ret 7` have equal constants).
- With `IRREF_PREP=lvn` (or `canonicalize_constants,simplify`), FTLC hoists the constant into b0, the three
  blocks become Ret-only, and FTLC replaces the Switch with `Br`. The plain text is the same up to value numbers,
  so the port cannot tell the two cases apart and exits 3.
- Ruled out: the port's switch_check and same_succ logic (the Ret-only path is correct once the constant
  placement is known). The plain text does not carry the placement.

## 2. Phi of equal constants on a Br-only arm (tests/st_switch_default_only.c)

Minimal C:

    int f(int x) {
      int r = 0;
      switch (x) {
        case 1: r = 1; break;
        case 2: r = 1; break;
        default: r = 1;
      }
      return r + x;
    }

- Without IRREF_PREP, FTLC keeps the Switch: each arm holds its own `Const #1` used by the phi, so the arm is
  not Br-only. The port would have merged the arms (wrong). It now exits 3 because the phi takes a constant from a
  Br-only arm (`br_path` in fold_constant_branches.rux).
- With `IRREF_PREP=lvn`, FTLC hoists the constant and merges the arms. The plain text differs only in value
  numbers, so the port exits 3 here too.
- Gap: a constant-phi guard that resolves this needs the placement of the Const, which only the full format
  (`IRREF_FULL=1`) shows. The port reads the plain format, so a full-format reader is the way to close this.
