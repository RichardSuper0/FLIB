macro setdomainname name, len {
    if name eq rdi
    else if name eq | name eq 0
        xors edi
    else if name in <rregs>
        mov rdi, name
    else if name eqtype 0 & _k_edi = _ep & _v_edi = name
    else if name eqtype 0
        mov edi, name
        _kv edi, name
    else
        mov edi, name
    end if
    if len eq rsi
    else if len eq | len eq 0
        xors esi
    else if len in <rregs>
        mov rsi, len
    else if len eqtype 0 & _k_esi = _ep & _v_esi = len
    else if len eqtype 0 & len >= -128 & len <= 127
        pp len, rsi
        _kv esi, len
    else if len eqtype 0 & (len < 0 | len > 0FFFFFFFFh)
        mov rsi, len
        _kv esi, len
    else if len eqtype 0
        mov esi, len
        _kv esi, len
    else
        mov esi, len
    end if
    xors eax
    mov al, 171
    syscall
}
