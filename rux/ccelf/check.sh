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


dynamic_test() {
  cat > "$WORK/d.c" <<'EOF'
#include <stdio.h>
int g = 7;
static int f(int x) { return x * 3; }
int main(void) {
  if (stdout == 0 || stderr == 0) return 9;
  printf("v=%d g=%d\n", f(5), g);
  puts("ok");
  fputs("err-line\n", stderr);
  fflush(stdout);
  return 4;
}
EOF
  RUL_LANG="$RUL_LANG" TMPDIR="$TMPDIR" sh rux/ccdriver/ftlc-rux.sh -S "$WORK/d.c" -o "$WORK/d.s" > "$WORK/d.log" 2>&1 || return 1
  as -o "$WORK/d.o" "$WORK/d.s" || return 1
  "$WORK/ccelf" -o "$WORK/d.cc" "$WORK/start.o" "$WORK/d.o" -lc -lm || return 1
  ld -dynamic-linker /lib64/ld-linux-x86-64.so.2 -o "$WORK/d.ld" "$WORK/start.o" "$WORK/d.o" -lc -lm || return 1
  "$WORK/d.cc" > "$WORK/d.cc.out" 2> "$WORK/d.cc.err"
  got=$?
  "$WORK/d.ld" > "$WORK/d.ld.out" 2> "$WORK/d.ld.err"
  want=$?
  if [ "$got" -ne "$want" ]; then
    echo "FAIL dynamic: exit $got, expected $want"
    return 1
  fi
  cmp -s "$WORK/d.cc.out" "$WORK/d.ld.out" || { echo "FAIL dynamic: stdout differs"; return 1; }
  cmp -s "$WORK/d.cc.err" "$WORK/d.ld.err" || { echo "FAIL dynamic: stderr differs"; return 1; }
  return 0
}


static_multi_test() {
  cat > "$WORK/m1.s" <<'EOF'
.text
.globl _start
_start:
  call helper
  movl %eax, %edi
  movl $60, %eax
  syscall
.data
.globl shared
.balign 8
shared:
  .quad 11
EOF
  cat > "$WORK/m2.s" <<'EOF'
.text
.globl helper
helper:
  movq shared(%rip), %rax
  addq $5, %rax
  ret
EOF
  as -o "$WORK/m1.o" "$WORK/m1.s" || return 1
  as -o "$WORK/m2.o" "$WORK/m2.s" || return 1
  "$WORK/ccelf" -static -o "$WORK/m.cc" "$WORK/m1.o" "$WORK/m2.o" || return 1
  "$WORK/m.cc"; got=$?
  ld -o "$WORK/m.ld" "$WORK/m1.o" "$WORK/m2.o" || return 1
  "$WORK/m.ld"; want=$?
  [ "$got" -eq "$want" ] || { echo "FAIL static multi: exit $got, expected $want"; return 1; }
  return 0
}

dynamic_multi_test() {
  cat > "$WORK/x1.c" <<'EOF'
#include <stdio.h>
extern int counter;
int twice(int x) { return x * 2; }
int main(void) {
  printf("counter=%d twice=%d\n", counter, twice(21));
  return counter + twice(3);
}
EOF
  cat > "$WORK/x2.c" <<'EOF'
int counter = 13;
EOF
  RUL_LANG="$RUL_LANG" TMPDIR="$TMPDIR" sh rux/ccdriver/ftlc-rux.sh -S "$WORK/x1.c" -o "$WORK/x1.s" > "$WORK/x1.log" 2>&1 || return 1
  RUL_LANG="$RUL_LANG" TMPDIR="$TMPDIR" sh rux/ccdriver/ftlc-rux.sh -S "$WORK/x2.c" -o "$WORK/x2.s" > "$WORK/x2.log" 2>&1 || return 1
  as -o "$WORK/x1.o" "$WORK/x1.s" || return 1
  as -o "$WORK/x2.o" "$WORK/x2.s" || return 1
  "$WORK/ccelf" -o "$WORK/x.cc" "$WORK/start.o" "$WORK/x1.o" "$WORK/x2.o" -lc || return 1
  ld -dynamic-linker /lib64/ld-linux-x86-64.so.2 -o "$WORK/x.ld" "$WORK/start.o" "$WORK/x1.o" "$WORK/x2.o" -lc || return 1
  "$WORK/x.cc" > "$WORK/x.cc.out" 2> "$WORK/x.cc.err"; got=$?
  "$WORK/x.ld" > "$WORK/x.ld.out" 2> "$WORK/x.ld.err"; want=$?
  [ "$got" -eq "$want" ] || { echo "FAIL dynamic multi: exit $got, expected $want"; return 1; }
  cmp -s "$WORK/x.cc.out" "$WORK/x.ld.out" || { echo "FAIL dynamic multi: stdout differs"; return 1; }
  cmp -s "$WORK/x.cc.err" "$WORK/x.ld.err" || { echo "FAIL dynamic multi: stderr differs"; return 1; }
  return 0
}


ccasm_input_test() {
  cat > "$WORK/ca1.s" <<'EOF'
.text
.globl foo
foo:
 mov $10, %eax
 ret
.data
.globl bar
bar:
 .quad 123
EOF
  cat > "$WORK/ca2.s" <<'EOF'
.text
.globl foo2
foo2:
 mov $7, %edi
 call exit
 ret
EOF
  cat > "$WORK/ca_start.s" <<'EOF'
.text
.globl _start
_start:
  call foo
  movl %eax, %edi
  movl $60, %eax
  syscall
EOF
  cat > "$WORK/ca_start2.s" <<'EOF'
.text
.globl _start
_start:
  call foo2
  movl $60, %eax
  xorl %edi, %edi
  syscall
EOF
  "$RUL_LANG/rux/build/ruxc" rux/ccasm/ccasm.rux "$WORK/ccasm" || return 1
  "$WORK/ccasm" < "$WORK/ca1.s" > "$WORK/ca1.obj" || return 1
  "$WORK/ccasm" < "$WORK/ca2.s" > "$WORK/ca2.obj" || return 1
  as -o "$WORK/ca_start.o" "$WORK/ca_start.s" || return 1
  as -o "$WORK/ca_start2.o" "$WORK/ca_start2.s" || return 1
  "$WORK/ccelf" -static -o "$WORK/ca1.exe" "$WORK/ca_start.o" "$WORK/ca1.obj" || return 1
  "$WORK/ca1.exe"; got=$?
  [ "$got" -eq 10 ] || { echo "FAIL ccasm static: exit $got, expected 10"; return 1; }
  "$WORK/ccelf" -o "$WORK/ca2.exe" "$WORK/ca_start2.o" "$WORK/ca2.obj" -lc || return 1
  "$WORK/ca2.exe"; got=$?
  [ "$got" -eq 7 ] || { echo "FAIL ccasm dynamic: exit $got, expected 7"; return 1; }
  return 0
}

if static_test; then
  pass=$((pass + 1))
  echo "ok static"
else
  fail=$((fail + 1))
fi

if static_multi_test; then
  pass=$((pass + 1))
  echo "ok static multi"
else
  fail=$((fail + 1))
fi

as -o "$WORK/start.o" rux/ccemit/start.s || exit 1
if dynamic_test; then
  pass=$((pass + 1))
  echo "ok dynamic"
else
  fail=$((fail + 1))
fi

if dynamic_multi_test; then
  pass=$((pass + 1))
  echo "ok dynamic multi"
else
  fail=$((fail + 1))
fi

if ccasm_input_test; then
  pass=$((pass + 1))
  echo "ok ccasm input"
else
  fail=$((fail + 1))
fi

echo "ccelf: $pass passed, $fail failed"
[ "$fail" -eq 0 ]
