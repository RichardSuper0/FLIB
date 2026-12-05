macro shutdown fd, how {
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
    if how eq rsi
    else if how eq | how eq 0
        xors esi
    else if how in <rregs>
        mov rsi, how
    else if how eqtype 0 & how >= -128 & how <= 127
        pp how, rsi
    else if how eqtype 0 & (how < 0 | how > 0FFFFFFFFh)
        mov rsi, how
    else
        mov esi, how
    end if
    pp 48, rax
    syscall
}
