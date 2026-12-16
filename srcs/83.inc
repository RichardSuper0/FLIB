macro mkdir path, mode {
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
    if mode eq rsi
    else if mode eq | mode eq 0
        xors esi
    else if mode in <rregs>
        mov rsi, mode
    else if mode eqtype 0 & _k_esi = _ep & _v_esi = mode
    else if mode eqtype 0 & mode >= -128 & mode <= 127
        pp mode, rsi
        _kv esi, mode
    else if mode eqtype 0 & (mode < 0 | mode > 0FFFFFFFFh)
        mov rsi, mode
        _kv esi, mode
    else if mode eqtype 0
        mov esi, mode
        _kv esi, mode
    else
        mov esi, mode
    end if
    pp 83, rax
    syscall
}
