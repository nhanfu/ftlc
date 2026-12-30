push %rbp
mov %rsp, %rbp
sub $16, %rsp
movl $1, -4(%rbp)
movzbl -4(%rbp), %eax
lea 8(%rbp), %rdx
imul $12, %rax, %rax
shl $3, %rax
add %rdx, %rax
movzbl (%rax), %ecx
cmp $0, %ecx
setne %al
movzbl %al, %eax
cmovne %rax, %rdx
leave
ret
