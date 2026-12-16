macro gettid {
    xors eax
    mov al, 186
    syscall
}
