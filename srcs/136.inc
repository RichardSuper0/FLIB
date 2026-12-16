macro ustat dev, ubuf {
    if dev eq rdi
    else if dev eq | dev eq 0
        xors edi
    else if dev in <rregs>
        mov rdi, dev
    else if dev eqtype 0 & _k_edi = _ep & _v_edi = dev
    else if dev eqtype 0 & dev >= -128 & dev <= 127
        pp dev, rdi
        _kv edi, dev
    else if dev eqtype 0 & (dev < 0 | dev > 0FFFFFFFFh)
        mov rdi, dev
        _kv edi, dev
    else if dev eqtype 0
        mov edi, dev
        _kv edi, dev
    else
        mov edi, dev
    end if
    if ubuf eq rsi
    else if ubuf eq | ubuf eq 0
        xors esi
    else if ubuf in <rregs>
        mov rsi, ubuf
    else if ubuf eqtype 0 & _k_esi = _ep & _v_esi = ubuf
    else if ubuf eqtype 0
        mov esi, ubuf
        _kv esi, ubuf
    else
        mov esi, ubuf
    end if
    xors eax
    mov al, 136
    syscall
}
