#!/bin/sh
# check.sh: build ccelf and test the linker against programs linked by ld.
set -u

ROOT=$(cd "$(dirname "$0")/../.." && pwd) || exit 1
cd "$ROOT" || exit 1

RUL_LANG=${RUL_LANG:-/home/nhanjs/projects/rul-wt/ruxc-fast}
TMPDIR=${TMPDIR:-/tmp}
export RUL_LANG TMPDIR

WORK=$(mktemp -d "$TMPDIR/ccelf-check.XXXXXX") || exit 1
trap 'rm -rf "$WORK"' EXIT HUP INT TERM

"$RUL_LANG/rux/build/ruxc" rux/ccelf/ccelf.rux "$WORK/ccelf" || { echo "FAIL build"; exit 1; }

pass=0
fail=0

static_test() {
  cat > "$WORK/s.s" <<'EOF'
.text
.globl _start
_start:
  leaq msg(%rip), %rsi
  movq val(%rip), %rax
  movq ptr(%rip), %rdx
  call addfunc
  movq %rax, %rdi
  movl $60, %eax
  syscall
addfunc:
  movq $7, %rcx
  addq %rcx, %rax
  ret
.section .rodata
msg:
  .byte 65
  .byte 66
  .byte 0
.data
.balign 8
val:
  .quad 30
ptr:
  .quad msg
.bss
.balign 8
buf:
  .zero 16
EOF
  as -o "$WORK/s.o" "$WORK/s.s" || return 1
  "$WORK/ccelf" -static -o "$WORK/ccelf.exe" "$WORK/s.o" || return 1
  "$WORK/ccelf.exe"
  got=$?
  ld -o "$WORK/ld.exe" "$WORK/s.o" || return 1
  "$WORK/ld.exe"
  want=$?
  if [ "$got" -ne "$want" ]; then
    echo "FAIL static: exit $got, expected $want"
    return 1
  fi
  return 0
}

if static_test; then
  pass=$((pass + 1))
  echo "ok static"
else
  fail=$((fail + 1))
fi

echo "ccelf: $pass passed, $fail failed"
[ "$fail" -eq 0 ]
