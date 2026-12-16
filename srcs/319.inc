macro memfd_create name, flags {
    if name eq rdi
    else if name eq | name eq 0
        xors edi
    else if name in <rregs>
        mov rdi, name
    else if name eqtype 0 & _k_edi = _ep & _v_edi = name
    else if name eqtype 0
        mov edi, name
        _kv edi, name
    else
        mov edi, name
    end if
    if flags eq rsi
    else if flags eq | flags eq 0
        xors esi
    else if flags in <rregs>
        mov rsi, flags
    else if flags eqtype 0 & _k_esi = _ep & _v_esi = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rsi
        _kv esi, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rsi, flags
        _kv esi, flags
    else if flags eqtype 0
        mov esi, flags
        _kv esi, flags
    else
        mov esi, flags
    end if
    mov eax, 319
    syscall
}
