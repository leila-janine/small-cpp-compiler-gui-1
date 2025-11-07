.section .text
.global main
main:
    push %rbp
    mov %rsp, %rbp
    mov %rbp, %rsp
    pop %rbp
    ret
