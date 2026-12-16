macro vhangup {
    xors eax
    mov al, 153
    syscall
}
