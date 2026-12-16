macro mkdirat dfd, path, mode {
    if dfd eq rdi
    else if dfd eq | dfd eq 0
        xors edi
    else if dfd in <rregs>
        mov rdi, dfd
    else if dfd eqtype 0 & _k_edi = _ep & _v_edi = dfd
    else if dfd eqtype 0 & dfd >= -128 & dfd <= 127
        pp dfd, rdi
        _kv edi, dfd
    else if dfd eqtype 0 & (dfd < 0 | dfd > 0FFFFFFFFh)
        mov rdi, dfd
        _kv edi, dfd
    else if dfd eqtype 0
        mov edi, dfd
        _kv edi, dfd
    else
        mov edi, dfd
    end if
    if path eq rsi
    else if path eq | path eq 0
        xors esi
    else if path in <rregs>
        mov rsi, path
    else if path eqtype 0 & _k_esi = _ep & _v_esi = path
    else if path eqtype 0
        mov esi, path
        _kv esi, path
    else
        mov esi, path
    end if
    if mode eq rdx
    else if mode eq | mode eq 0
        xors edx
    else if mode in <rregs>
        mov rdx, mode
    else if mode eqtype 0 & _k_edx = _ep & _v_edx = mode
    else if mode eqtype 0 & mode >= -128 & mode <= 127
        pp mode, rdx
        _kv edx, mode
    else if mode eqtype 0 & (mode < 0 | mode > 0FFFFFFFFh)
        mov rdx, mode
        _kv edx, mode
    else if mode eqtype 0
        mov edx, mode
        _kv edx, mode
    else
        mov edx, mode
    end if
    mov eax, 258
    syscall
}
