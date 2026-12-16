macro pidfd_getfd pidfd, fd, flags {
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
    if fd eq rsi
    else if fd eq | fd eq 0
        xors esi
    else if fd in <rregs>
        mov rsi, fd
    else if fd eqtype 0 & _k_esi = _ep & _v_esi = fd
    else if fd eqtype 0 & fd >= -128 & fd <= 127
        pp fd, rsi
        _kv esi, fd
    else if fd eqtype 0 & (fd < 0 | fd > 0FFFFFFFFh)
        mov rsi, fd
        _kv esi, fd
    else if fd eqtype 0
        mov esi, fd
        _kv esi, fd
    else
        mov esi, fd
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
    mov eax, 438
    syscall
}
