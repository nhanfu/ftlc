top:
jmp top
jne top
call top
jmp fwd
je fwd
fwd:
movq top(%rip), %rax
movq fwd(%rip), %rcx
movq top-8(%rip), %rdx
