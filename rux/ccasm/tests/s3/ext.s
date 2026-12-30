.quad ext
.long ext+4
movq ext(%rip), %rax
jmp ext
call printf
