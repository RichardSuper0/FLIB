macro restart_syscall {
    xors eax
    mov al, 219
    syscall
}
