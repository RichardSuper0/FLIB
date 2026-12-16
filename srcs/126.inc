macro capset header, dat {
    if header eq rdi
    else if header eq | header eq 0
        xors edi
    else if header in <rregs>
        mov rdi, header
    else if header eqtype 0 & _k_edi = _ep & _v_edi = header
    else if header eqtype 0 & header >= -128 & header <= 127
        pp header, rdi
        _kv edi, header
    else if header eqtype 0 & (header < 0 | header > 0FFFFFFFFh)
        mov rdi, header
        _kv edi, header
    else if header eqtype 0
        mov edi, header
        _kv edi, header
    else
        mov edi, header
    end if
    if dat eq rsi
    else if dat eq | dat eq 0
        xors esi
    else if dat in <rregs>
        mov rsi, dat
    else if dat eqtype 0 & _k_esi = _ep & _v_esi = dat
    else if dat eqtype 0 & dat >= -128 & dat <= 127
        pp dat, rsi
        _kv esi, dat
    else if dat eqtype 0 & (dat < 0 | dat > 0FFFFFFFFh)
        mov rsi, dat
        _kv esi, dat
    else if dat eqtype 0
        mov esi, dat
        _kv esi, dat
    else
        mov esi, dat
    end if
    pp 126, rax
    syscall
}
