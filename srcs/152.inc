macro munlockall {
    xors eax
    mov al, 152
    syscall
}
