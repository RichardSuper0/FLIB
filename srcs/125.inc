macro capget header, dataptr {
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
    if dataptr eq rsi
    else if dataptr eq | dataptr eq 0
        xors esi
    else if dataptr in <rregs>
        mov rsi, dataptr
    else if dataptr eqtype 0 & _k_esi = _ep & _v_esi = dataptr
    else if dataptr eqtype 0 & dataptr >= -128 & dataptr <= 127
        pp dataptr, rsi
        _kv esi, dataptr
    else if dataptr eqtype 0 & (dataptr < 0 | dataptr > 0FFFFFFFFh)
        mov rsi, dataptr
        _kv esi, dataptr
    else if dataptr eqtype 0
        mov esi, dataptr
        _kv esi, dataptr
    else
        mov esi, dataptr
    end if
    pp 125, rax
    syscall
}
