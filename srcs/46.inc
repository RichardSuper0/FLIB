macro sendmsg fd, msg, flags {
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
    if msg eq rsi
    else if msg eq | msg eq 0
        xors esi
    else if msg in <rregs>
        mov rsi, msg
    else
        mov esi, msg
    end if
    if flags eq rdx
    else if flags eq | flags eq 0
        xors edx
    else if flags in <rregs>
        mov rdx, flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rdx
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rdx, flags
    else
        mov edx, flags
    end if
    pp 46, rax
    syscall
}
