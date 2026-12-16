macro init_module umod, len, uargs {
    if umod eq rdi
    else if umod eq | umod eq 0
        xors edi
    else if umod in <rregs>
        mov rdi, umod
    else if umod eqtype 0 & _k_edi = _ep & _v_edi = umod
    else if umod eqtype 0
        mov edi, umod
        _kv edi, umod
    else
        mov edi, umod
    end if
    if len eq rsi
    else if len eq | len eq 0
        xors esi
    else if len in <rregs>
        mov rsi, len
    else if len eqtype 0 & _k_esi = _ep & _v_esi = len
    else if len eqtype 0 & len >= -128 & len <= 127
        pp len, rsi
        _kv esi, len
    else if len eqtype 0 & (len < 0 | len > 0FFFFFFFFh)
        mov rsi, len
        _kv esi, len
    else if len eqtype 0
        mov esi, len
        _kv esi, len
    else
        mov esi, len
    end if
    if uargs eq rdx
    else if uargs eq | uargs eq 0
        xors edx
    else if uargs in <rregs>
        mov rdx, uargs
    else if uargs eqtype 0 & _k_edx = _ep & _v_edx = uargs
    else if uargs eqtype 0
        mov edx, uargs
        _kv edx, uargs
    else
        mov edx, uargs
    end if
    xors eax
    mov al, 175
    syscall
}
