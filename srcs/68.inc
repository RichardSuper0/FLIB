macro msgget key, msgflg {
    if key eq rdi
    else if key eq | key eq 0
        xors edi
    else if key in <rregs>
        mov rdi, key
    else if key eqtype 0 & _k_edi = _ep & _v_edi = key
    else if key eqtype 0 & key >= -128 & key <= 127
        pp key, rdi
        _kv edi, key
    else if key eqtype 0 & (key < 0 | key > 0FFFFFFFFh)
        mov rdi, key
        _kv edi, key
    else if key eqtype 0
        mov edi, key
        _kv edi, key
    else
        mov edi, key
    end if
    if msgflg eq rsi
    else if msgflg eq | msgflg eq 0
        xors esi
    else if msgflg in <rregs>
        mov rsi, msgflg
    else if msgflg eqtype 0 & _k_esi = _ep & _v_esi = msgflg
    else if msgflg eqtype 0 & msgflg >= -128 & msgflg <= 127
        pp msgflg, rsi
        _kv esi, msgflg
    else if msgflg eqtype 0 & (msgflg < 0 | msgflg > 0FFFFFFFFh)
        mov rsi, msgflg
        _kv esi, msgflg
    else if msgflg eqtype 0
        mov esi, msgflg
        _kv esi, msgflg
    else
        mov esi, msgflg
    end if
    pp 68, rax
    syscall
}
