movl -2147483648(%rax), %eax
movq 2147483647(%rax), %rax
movq -2147483648(%rax), %rax
movq (%rax,,2), %rcx
movq 8(,%rax,1), %rcx
movl (%rsp), %r8d
