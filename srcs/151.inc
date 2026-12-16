macro mlockall flags {
    if flags eq rdi
    else if flags eq | flags eq 0
        xors edi
    else if flags in <rregs>
        mov rdi, flags
    else if flags eqtype 0 & _k_edi = _ep & _v_edi = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rdi
        _kv edi, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rdi, flags
        _kv edi, flags
    else if flags eqtype 0
        mov edi, flags
        _kv edi, flags
    else
        mov edi, flags
    end if
    xors eax
    mov al, 151
    syscall
}
