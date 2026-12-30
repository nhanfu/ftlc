testb %r9b, (%rax)
testq %rbx, (%rcx)
testl %r10d, %r11d
orq %rsp, %rbp
andl $-16, %esp
movq $0x123456789, %r8
movq %rax, 0x1000
movq (%rax,,4), %rcx
movq 0x10(%rax), %rax
movq 16 (%rax), %rax
movq ( %rax ), %rbx
movq (%rax ,%rbx , 2), %rcx
movq (1+2)(%rax), %rcx
movq -(4)(%rsp), %rcx
movq 1<<4, %rax
movq 0x10 ( , %rax , 8 ), %rcx
movabsq $5, %rax
movabsq $-1, %r9
movabsq $0x100000000, %rbx
movq $0x7fffffffffffffff, %rcx
