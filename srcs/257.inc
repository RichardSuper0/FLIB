macro openat dfd, file, flags, mode {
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
    if file eq rsi
    else if file eq | file eq 0
        xors esi
    else if file in <rregs>
        mov rsi, file
    else if file eqtype 0 & _k_esi = _ep & _v_esi = file
    else if file eqtype 0
        mov esi, file
        _kv esi, file
    else
        mov esi, file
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
    if mode eq r10
    else if mode eq | mode eq 0
        xors r10d
    else if mode in <rregs>
        mov r10, mode
    else if mode eqtype 0 & _k_r10d = _ep & _v_r10d = mode
    else if mode eqtype 0 & mode >= -128 & mode <= 127
        pp mode, r10
        _kv r10d, mode
    else if mode eqtype 0 & (mode < 0 | mode > 0FFFFFFFFh)
        mov r10, mode
        _kv r10d, mode
    else if mode eqtype 0
        mov r10d, mode
        _kv r10d, mode
    else
        mov r10d, mode
    end if
    mov eax, 257
    syscall
}
