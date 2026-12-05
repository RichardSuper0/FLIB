macro pipe2 fds, flags {
    if fds eq rdi
    else if fds eq | fds eq 0
        xors edi
    else if fds in <rregs>
        mov rdi, fds
    else
        mov edi, fds
    end if
    if flags eq rsi
    else if flags eq | flags eq 0
        xors esi
    else if flags in <rregs>
        mov rsi, flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rsi
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rsi, flags
    else
        mov esi, flags
    end if
    mov eax, 293
    syscall
}
