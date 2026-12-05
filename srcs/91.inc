macro fchmod fd, mode {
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
    if mode eq rsi
    else if mode eq | mode eq 0
        xors esi
    else if mode in <rregs>
        mov rsi, mode
    else if mode eqtype 0 & mode >= -128 & mode <= 127
        pp mode, rsi
    else if mode eqtype 0 & (mode < 0 | mode > 0FFFFFFFFh)
        mov rsi, mode
    else
        mov esi, mode
    end if
    pp 91, rax
    syscall
}
