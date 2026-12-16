macro madvise addr, length, advice {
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
    if advice eq rdx
    else if advice eq | advice eq 0
        xors edx
    else if advice in <rregs>
        mov rdx, advice
    else if advice eqtype 0 & _k_edx = _ep & _v_edx = advice
    else if advice eqtype 0 & advice >= -128 & advice <= 127
        pp advice, rdx
        _kv edx, advice
    else if advice eqtype 0 & (advice < 0 | advice > 0FFFFFFFFh)
        mov rdx, advice
        _kv edx, advice
    else if advice eqtype 0
        mov edx, advice
        _kv edx, advice
    else
        mov edx, advice
    end if
    pp 28, rax
    syscall
}
