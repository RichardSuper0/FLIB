macro accept4 fd, addr, addrlen, flags {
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
    if addr eq rsi
    else if addr eq | addr eq 0
        xors esi
    else if addr in <rregs>
        mov rsi, addr
    else if addr eqtype 0 & _k_esi = _ep & _v_esi = addr
    else if addr eqtype 0
        mov esi, addr
        _kv esi, addr
    else
        mov esi, addr
    end if
    if addrlen eq rdx
    else if addrlen eq | addrlen eq 0
        xors edx
    else if addrlen in <rregs>
        mov rdx, addrlen
    else if addrlen eqtype 0 & _k_edx = _ep & _v_edx = addrlen
    else if addrlen eqtype 0
        mov edx, addrlen
        _kv edx, addrlen
    else
        mov edx, addrlen
    end if
    if flags eq r10
    else if flags eq | flags eq 0
        xors r10d
    else if flags in <rregs>
        mov r10, flags
    else if flags eqtype 0 & _k_r10d = _ep & _v_r10d = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r10
        _kv r10d, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r10, flags
        _kv r10d, flags
    else if flags eqtype 0
        mov r10d, flags
        _kv r10d, flags
    else
        mov r10d, flags
    end if
    mov eax, 288
    syscall
}
