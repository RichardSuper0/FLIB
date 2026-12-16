macro getitimer which, value {
    if which eq rdi
    else if which eq | which eq 0
        xors edi
    else if which in <rregs>
        mov rdi, which
    else if which eqtype 0 & _k_edi = _ep & _v_edi = which
    else if which eqtype 0 & which >= -128 & which <= 127
        pp which, rdi
        _kv edi, which
    else if which eqtype 0 & (which < 0 | which > 0FFFFFFFFh)
        mov rdi, which
        _kv edi, which
    else if which eqtype 0
        mov edi, which
        _kv edi, which
    else
        mov edi, which
    end if
    if value eq rsi
    else if value eq | value eq 0
        xors esi
    else if value in <rregs>
        mov rsi, value
    else if value eqtype 0 & _k_esi = _ep & _v_esi = value
    else if value eqtype 0
        mov esi, value
        _kv esi, value
    else
        mov esi, value
    end if
    pp 36, rax
    syscall
}
