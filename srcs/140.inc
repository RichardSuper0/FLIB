macro getpriority which, who {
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
    if who eq rsi
    else if who eq | who eq 0
        xors esi
    else if who in <rregs>
        mov rsi, who
    else if who eqtype 0 & _k_esi = _ep & _v_esi = who
    else if who eqtype 0 & who >= -128 & who <= 127
        pp who, rsi
        _kv esi, who
    else if who eqtype 0 & (who < 0 | who > 0FFFFFFFFh)
        mov rsi, who
        _kv esi, who
    else if who eqtype 0
        mov esi, who
        _kv esi, who
    else
        mov esi, who
    end if
    xors eax
    mov al, 140
    syscall
}
