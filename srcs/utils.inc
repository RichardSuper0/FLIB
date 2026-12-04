define rregs rax,rbx,rcx,rdx,rsi,rdi,rbp,rsp,r8,r9,r10,r11,r12,r13,r14,r15

macro pp val, reg {
    push val
    pop reg
}
