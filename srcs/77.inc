macro ftruncate fd, length {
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
    if length eq rsi
    else if length eq | length eq 0
        xors esi
    else if length in <rregs>
        mov rsi, length
    else if length eqtype 0 & length >= -128 & length <= 127
        pp length, rsi
    else if length eqtype 0 & (length < 0 | length > 0FFFFFFFFh)
        mov rsi, length
    else
        mov esi, length
    end if
    pp 77, rax
    syscall
}
