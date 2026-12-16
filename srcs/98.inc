macro getrusage who, ru {
    if who eq rdi
    else if who eq | who eq 0
        xors edi
    else if who in <rregs>
        mov rdi, who
    else if who eqtype 0 & _k_edi = _ep & _v_edi = who
    else if who eqtype 0 & who >= -128 & who <= 127
        pp who, rdi
        _kv edi, who
    else if who eqtype 0 & (who < 0 | who > 0FFFFFFFFh)
        mov rdi, who
        _kv edi, who
    else if who eqtype 0
        mov edi, who
        _kv edi, who
    else
        mov edi, who
    end if
    if ru eq rsi
    else if ru eq | ru eq 0
        xors esi
    else if ru in <rregs>
        mov rsi, ru
    else if ru eqtype 0 & _k_esi = _ep & _v_esi = ru
    else if ru eqtype 0
        mov esi, ru
        _kv esi, ru
    else
        mov esi, ru
    end if
    pp 98, rax
    syscall
}
