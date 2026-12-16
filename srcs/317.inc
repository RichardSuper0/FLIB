macro seccomp op, flags, uargs {
    if op eq rdi
    else if op eq | op eq 0
        xors edi
    else if op in <rregs>
        mov rdi, op
    else if op eqtype 0 & _k_edi = _ep & _v_edi = op
    else if op eqtype 0 & op >= -128 & op <= 127
        pp op, rdi
        _kv edi, op
    else if op eqtype 0 & (op < 0 | op > 0FFFFFFFFh)
        mov rdi, op
        _kv edi, op
    else if op eqtype 0
        mov edi, op
        _kv edi, op
    else
        mov edi, op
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
    mov eax, 317
    syscall
}
