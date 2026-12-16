macro process_mrelease pidfd, flags {
    if pidfd eq rdi
    else if pidfd eq | pidfd eq 0
        xors edi
    else if pidfd in <rregs>
        mov rdi, pidfd
    else if pidfd eqtype 0 & _k_edi = _ep & _v_edi = pidfd
    else if pidfd eqtype 0 & pidfd >= -128 & pidfd <= 127
        pp pidfd, rdi
        _kv edi, pidfd
    else if pidfd eqtype 0 & (pidfd < 0 | pidfd > 0FFFFFFFFh)
        mov rdi, pidfd
        _kv edi, pidfd
    else if pidfd eqtype 0
        mov edi, pidfd
        _kv edi, pidfd
    else
        mov edi, pidfd
    end if
    if flags eq rsi
    else if flags eq | flags eq 0
        xors esi
    else if flags in <rregs>
        mov rsi, flags
    else if flags eqtype 0 & _k_esi = _ep & _v_esi = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rsi
        _kv esi, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rsi, flags
        _kv esi, flags
    else if flags eqtype 0
        mov esi, flags
        _kv esi, flags
    else
        mov esi, flags
    end if
    mov eax, 448
    syscall
}
