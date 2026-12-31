.text
.globl _start
_start:
  movq (%rsp), %rdi
  leaq 8(%rsp), %rsi
  leaq 16(%rsp,%rdi,8), %rdx
  call main
  movl %eax, %edi
  call exit
# the atomic operations behind the __atomic_* and __sync_* builtins (ccast/inc/predef-c.txt)
# __rux_atomic_rmw(ptr, value, size, op): op 0 add, 1 sub, 2 and, 3 or, 4 xor, 5 nand, 6 exchange; returns the old value
.globl __rux_atomic_rmw
__rux_atomic_rmw:
  cmpq $4, %rdx
  je __rux_rmw_load4
  cmpq $8, %rdx
  je __rux_rmw_load8
  cmpq $2, %rdx
  je __rux_rmw_load2
  movb (%rdi), %al
  jmp __rux_rmw_again
__rux_rmw_load2:
  movw (%rdi), %ax
  jmp __rux_rmw_again
__rux_rmw_load4:
  movl (%rdi), %eax
  jmp __rux_rmw_again
__rux_rmw_load8:
  movq (%rdi), %rax
__rux_rmw_again:
  movq %rax, %r8
  cmpq $0, %rcx
  je __rux_rmw_add
  cmpq $1, %rcx
  je __rux_rmw_sub
  cmpq $2, %rcx
  je __rux_rmw_and
  cmpq $3, %rcx
  je __rux_rmw_or
  cmpq $4, %rcx
  je __rux_rmw_xor
  cmpq $5, %rcx
  je __rux_rmw_nand
  movq %rsi, %r8
  jmp __rux_rmw_store
__rux_rmw_add:
  addq %rsi, %r8
  jmp __rux_rmw_store
__rux_rmw_sub:
  subq %rsi, %r8
  jmp __rux_rmw_store
__rux_rmw_and:
  andq %rsi, %r8
  jmp __rux_rmw_store
__rux_rmw_or:
  orq %rsi, %r8
  jmp __rux_rmw_store
__rux_rmw_xor:
  xorq %rsi, %r8
  jmp __rux_rmw_store
__rux_rmw_nand:
  andq %rsi, %r8
  notq %r8
__rux_rmw_store:
  cmpq $4, %rdx
  je __rux_rmw_store4
  cmpq $8, %rdx
  je __rux_rmw_store8
  cmpq $2, %rdx
  je __rux_rmw_store2
  .byte 0xf0, 0x44, 0x0f, 0xb0, 0x07
  jmp __rux_rmw_check
__rux_rmw_store2:
  .byte 0x66, 0xf0, 0x44, 0x0f, 0xb1, 0x07
  jmp __rux_rmw_check
__rux_rmw_store4:
  .byte 0xf0, 0x44, 0x0f, 0xb1, 0x07
  jmp __rux_rmw_check
__rux_rmw_store8:
  .byte 0xf0, 0x4c, 0x0f, 0xb1, 0x07
__rux_rmw_check:
  jne __rux_rmw_again
  ret
# __rux_atomic_cas(ptr, expected, desired, size): the value that was there
.globl __rux_atomic_cas
__rux_atomic_cas:
  movq %rsi, %rax
  movq %rdx, %r8
  cmpq $4, %rcx
  je __rux_cas4
  cmpq $8, %rcx
  je __rux_cas8
  cmpq $2, %rcx
  je __rux_cas2
  .byte 0xf0, 0x44, 0x0f, 0xb0, 0x07
  ret
__rux_cas2:
  .byte 0x66, 0xf0, 0x44, 0x0f, 0xb1, 0x07
  ret
__rux_cas4:
  .byte 0xf0, 0x44, 0x0f, 0xb1, 0x07
  ret
__rux_cas8:
  .byte 0xf0, 0x4c, 0x0f, 0xb1, 0x07
  ret
.globl __rux_atomic_fence
__rux_atomic_fence:
  .byte 0x0f, 0xae, 0xf0
  ret
# alloca(n): move the stack pointer down by n rounded up to 16 and return it (the caller keeps its frame in rbp)
.globl alloca
alloca:
  .byte 0x5a
  .byte 0x48, 0x83, 0xc7, 0x0f
  .byte 0x48, 0x83, 0xe7, 0xf0
  .byte 0x48, 0x29, 0xfc
  .byte 0x48, 0x89, 0xe0
  .byte 0xff, 0xe2
.section .note.GNU-stack,"",@progbits
