macro access file, mode {
    if file eq rdi
    else if file eq | file eq 0
        xors edi
    else if file in <rregs>
        mov rdi, file
    else if file eqtype 0 & _k_edi = _ep & _v_edi = file
    else if file eqtype 0
        mov edi, file
        _kv edi, file
    else
        mov edi, file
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
    pp 21, rax
    syscall
}
