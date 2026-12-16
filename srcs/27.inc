macro mincore addr, length, vec {
    if addr eq rdi
    else if addr eq | addr eq 0
        xors edi
    else if addr in <rregs>
        mov rdi, addr
    else if addr eqtype 0 & _k_edi = _ep & _v_edi = addr
    else if addr eqtype 0
        mov edi, addr
        _kv edi, addr
    else
        mov edi, addr
    end if
    if length eq rsi
    else if length eq | length eq 0
        xors esi
    else if length in <rregs>
        mov rsi, length
    else if length eqtype 0 & _k_esi = _ep & _v_esi = length
    else if length eqtype 0 & length >= -128 & length <= 127
        pp length, rsi
        _kv esi, length
    else if length eqtype 0 & (length < 0 | length > 0FFFFFFFFh)
        mov rsi, length
        _kv esi, length
    else if length eqtype 0
        mov esi, length
        _kv esi, length
    else
        mov esi, length
    end if
    if vec eq rdx
    else if vec eq | vec eq 0
        xors edx
    else if vec in <rregs>
        mov rdx, vec
    else if vec eqtype 0 & _k_edx = _ep & _v_edx = vec
    else if vec eqtype 0
        mov edx, vec
        _kv edx, vec
    else
        mov edx, vec
    end if
    pp 27, rax
    syscall
}
