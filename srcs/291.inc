macro epoll_create1 flags {
    if flags eq rdi
    else if flags eq | flags eq 0
        xors edi
    else if flags in <rregs>
        mov rdi, flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rdi
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rdi, flags
    else
        mov edi, flags
    end if
    mov eax, 291
    syscall
}
