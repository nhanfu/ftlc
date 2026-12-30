.text
.globl _start
_start:
  movq (%rsp), %rdi
  leaq 8(%rsp), %rsi
  leaq 16(%rsp,%rdi,8), %rdx
  call main
  movl %eax, %edi
  call exit
.section .note.GNU-stack,"",@progbits
