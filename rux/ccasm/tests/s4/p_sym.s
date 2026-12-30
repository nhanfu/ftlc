lea tbl(%rip), %rax
lea tbl+8(%rip), %r9
call *tbl(%rip)
jmp *tbl-4(%rip)
cmovne tbl(%rip), %rax
incq tbl(%rip)
shll $1, tbl(%rip)
tbl:
ret
