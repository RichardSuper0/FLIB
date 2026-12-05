macro accept4 fd, addr, addrlen, flags {
    if fd eq rdi
    else if fd eq | fd eq 0
        xors edi
    else if fd in <rregs>
        mov rdi, fd
    else if fd eqtype 0 & fd >= -128 & fd <= 127
        pp fd, rdi
    else if fd eqtype 0 & (fd < 0 | fd > 0FFFFFFFFh)
        mov rdi, fd
    else
        mov edi, fd
    end if
    if addr eq rsi
    else if addr eq | addr eq 0
        xors esi
    else if addr in <rregs>
        mov rsi, addr
    else
        mov esi, addr
    end if
    if addrlen eq rdx
    else if addrlen eq | addrlen eq 0
        xors edx
    else if addrlen in <rregs>
        mov rdx, addrlen
    else
        mov edx, addrlen
    end if
    if flags eq r10
    else if flags eq | flags eq 0
        xors r10d
    else if flags in <rregs>
        mov r10, flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r10
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r10, flags
    else
        mov r10d, flags
    end if
    mov eax, 288
    syscall
}
