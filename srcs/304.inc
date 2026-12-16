macro open_by_handle_at mountdirfd, handle, flags {
    if mountdirfd eq rdi
    else if mountdirfd eq | mountdirfd eq 0
        xors edi
    else if mountdirfd in <rregs>
        mov rdi, mountdirfd
    else if mountdirfd eqtype 0 & _k_edi = _ep & _v_edi = mountdirfd
    else if mountdirfd eqtype 0 & mountdirfd >= -128 & mountdirfd <= 127
        pp mountdirfd, rdi
        _kv edi, mountdirfd
    else if mountdirfd eqtype 0 & (mountdirfd < 0 | mountdirfd > 0FFFFFFFFh)
        mov rdi, mountdirfd
        _kv edi, mountdirfd
    else if mountdirfd eqtype 0
        mov edi, mountdirfd
        _kv edi, mountdirfd
    else
        mov edi, mountdirfd
    end if
    if handle eq rsi
    else if handle eq | handle eq 0
        xors esi
    else if handle in <rregs>
        mov rsi, handle
    else if handle eqtype 0 & _k_esi = _ep & _v_esi = handle
    else if handle eqtype 0
        mov esi, handle
        _kv esi, handle
    else
        mov esi, handle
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
    mov eax, 304
    syscall
}
