macro pkey_alloc flags, init_val {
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
    if init_val eq rsi
    else if init_val eq | init_val eq 0
        xors esi
    else if init_val in <rregs>
        mov rsi, init_val
    else if init_val eqtype 0 & _k_esi = _ep & _v_esi = init_val
    else if init_val eqtype 0 & init_val >= -128 & init_val <= 127
        pp init_val, rsi
        _kv esi, init_val
    else if init_val eqtype 0 & (init_val < 0 | init_val > 0FFFFFFFFh)
        mov rsi, init_val
        _kv esi, init_val
    else if init_val eqtype 0
        mov esi, init_val
        _kv esi, init_val
    else
        mov esi, init_val
    end if
    mov eax, 330
    syscall
}
