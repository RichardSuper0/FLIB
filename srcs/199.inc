macro fremovexattr fd, name {
    if fd eq rdi
    else if fd eq | fd eq 0
        xors edi
    else if fd in <rregs>
        mov rdi, fd
    else if fd eqtype 0 & _k_edi = _ep & _v_edi = fd
    else if fd eqtype 0 & fd >= -128 & fd <= 127
        pp fd, rdi
        _kv edi, fd
    else if fd eqtype 0 & (fd < 0 | fd > 0FFFFFFFFh)
        mov rdi, fd
        _kv edi, fd
    else if fd eqtype 0
        mov edi, fd
        _kv edi, fd
    else
        mov edi, fd
    end if
    if name eq rsi
    else if name eq | name eq 0
        xors esi
    else if name in <rregs>
        mov rsi, name
    else if name eqtype 0 & _k_esi = _ep & _v_esi = name
    else if name eqtype 0
        mov esi, name
        _kv esi, name
    else
        mov esi, name
    end if
    xors eax
    mov al, 199
    syscall
}
