macro inotify_init {
    xors eax
    mov al, 253
    syscall
}
