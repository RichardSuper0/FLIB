macro open_tree dfd, path, flags {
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
    if flags eq rdx
    else if flags eq | flags eq 0
        xors edx
    else if flags in <rregs>
        mov rdx, flags
    else if flags eqtype 0 & _k_edx = _ep & _v_edx = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rdx
        _kv edx, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rdx, flags
        _kv edx, flags
    else if flags eqtype 0
        mov edx, flags
        _kv edx, flags
    else
        mov edx, flags
    end if
    mov eax, 428
    syscall
}
