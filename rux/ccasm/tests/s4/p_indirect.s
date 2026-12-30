jmp *%rax
call *%r11
jmp *(%rax)
call *8(%rbx,%rcx,2)
jmp *(%r12)
call *(%rbp)
jmp *%rsp
call *(%r13)
