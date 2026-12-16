macro settimeofday tv, tz {
    if tv eq rdi
    else if tv eq | tv eq 0
        xors edi
    else if tv in <rregs>
        mov rdi, tv
    else if tv eqtype 0 & _k_edi = _ep & _v_edi = tv
    else if tv eqtype 0
        mov edi, tv
        _kv edi, tv
    else
        mov edi, tv
    end if
    if tz eq rsi
    else if tz eq | tz eq 0
        xors esi
    else if tz in <rregs>
        mov rsi, tz
    else if tz eqtype 0 & _k_esi = _ep & _v_esi = tz
    else if tz eqtype 0
        mov esi, tz
        _kv esi, tz
    else
        mov esi, tz
    end if
    xors eax
    mov al, 164
    syscall
}
