macro truncate path, length {
    if path eq rdi
    else if path eq | path eq 0
        xors edi
    else if path in <rregs>
        mov rdi, path
    else if path eqtype 0 & _k_edi = _ep & _v_edi = path
    else if path eqtype 0
        mov edi, path
        _kv edi, path
    else
        mov edi, path
    end if
    if length eq rsi
    else if length eq | length eq 0
        xors esi
    else if length in <rregs>
        mov rsi, length
    else if length eqtype 0 & _k_esi = _ep & _v_esi = length
    else if length eqtype 0 & length >= -128 & length <= 127
        pp length, rsi
        _kv esi, length
    else if length eqtype 0 & (length < 0 | length > 0FFFFFFFFh)
        mov rsi, length
        _kv esi, length
    else if length eqtype 0
        mov esi, length
        _kv esi, length
    else
        mov esi, length
    end if
    pp 76, rax
    syscall
}
