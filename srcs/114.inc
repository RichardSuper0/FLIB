macro setregid rgid, egid {
    if rgid eq rdi
    else if rgid eq | rgid eq 0
        xors edi
    else if rgid in <rregs>
        mov rdi, rgid
    else if rgid eqtype 0 & _k_edi = _ep & _v_edi = rgid
    else if rgid eqtype 0 & rgid >= -128 & rgid <= 127
        pp rgid, rdi
        _kv edi, rgid
    else if rgid eqtype 0 & (rgid < 0 | rgid > 0FFFFFFFFh)
        mov rdi, rgid
        _kv edi, rgid
    else if rgid eqtype 0
        mov edi, rgid
        _kv edi, rgid
    else
        mov edi, rgid
    end if
    if egid eq rsi
    else if egid eq | egid eq 0
        xors esi
    else if egid in <rregs>
        mov rsi, egid
    else if egid eqtype 0 & _k_esi = _ep & _v_esi = egid
    else if egid eqtype 0 & egid >= -128 & egid <= 127
        pp egid, rsi
        _kv esi, egid
    else if egid eqtype 0 & (egid < 0 | egid > 0FFFFFFFFh)
        mov rsi, egid
        _kv esi, egid
    else if egid eqtype 0
        mov esi, egid
        _kv esi, egid
    else
        mov esi, egid
    end if
    pp 114, rax
    syscall
}
