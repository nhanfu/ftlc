.text
.globl _start
_start:
  call main
  movl %eax, %edi
  call exit
.section .note.GNU-stack,"",@progbits
