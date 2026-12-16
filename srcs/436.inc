macro close_range fd, max_fd, flags {
    if fd eq rdi
    else if fd eq | fd eq 0
        xors edi
    else if fd in <rregs>
        mov rdi, fd
    else if fd eqtype 0 & _k_edi = _ep & _v_edi = fd
    else if fd eqtype 0 & fd >= -128 & fd <= 127
        pp fd, rdi
        _kv edi, fd
    else if fd eqtype 0 & (fd < 0 | fd > 0FFFFFFFFh)
        mov rdi, fd
        _kv edi, fd
    else if fd eqtype 0
        mov edi, fd
        _kv edi, fd
    else
        mov edi, fd
    end if
    if max_fd eq rsi
    else if max_fd eq | max_fd eq 0
        xors esi
    else if max_fd in <rregs>
        mov rsi, max_fd
    else if max_fd eqtype 0 & _k_esi = _ep & _v_esi = max_fd
    else if max_fd eqtype 0 & max_fd >= -128 & max_fd <= 127
        pp max_fd, rsi
        _kv esi, max_fd
    else if max_fd eqtype 0 & (max_fd < 0 | max_fd > 0FFFFFFFFh)
        mov rsi, max_fd
        _kv esi, max_fd
    else if max_fd eqtype 0
        mov esi, max_fd
        _kv esi, max_fd
    else
        mov esi, max_fd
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
    mov eax, 436
    syscall
}
