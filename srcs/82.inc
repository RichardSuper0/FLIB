macro rename old, new {
    if old eq rdi
    else if old eq | old eq 0
        xors edi
    else if old in <rregs>
        mov rdi, old
    else if old eqtype 0 & _k_edi = _ep & _v_edi = old
    else if old eqtype 0
        mov edi, old
        _kv edi, old
    else
        mov edi, old
    end if
    if new eq rsi
    else if new eq | new eq 0
        xors esi
    else if new in <rregs>
        mov rsi, new
    else if new eqtype 0 & _k_esi = _ep & _v_esi = new
    else if new eqtype 0
        mov esi, new
        _kv esi, new
    else
        mov esi, new
    end if
    pp 82, rax
    syscall
}
