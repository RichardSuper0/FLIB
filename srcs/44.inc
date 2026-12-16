macro sendto fd, buf, len, flags, addr, addrlen {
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
    if buf eq rsi
    else if buf eq | buf eq 0
        xors esi
    else if buf in <rregs>
        mov rsi, buf
    else if buf eqtype 0 & _k_esi = _ep & _v_esi = buf
    else if buf eqtype 0
        mov esi, buf
        _kv esi, buf
    else
        mov esi, buf
    end if
    if len eq rdx
    else if len eq | len eq 0
        xors edx
    else if len in <rregs>
        mov rdx, len
    else if len eqtype 0 & _k_edx = _ep & _v_edx = len
    else if len eqtype 0 & len >= -128 & len <= 127
        pp len, rdx
        _kv edx, len
    else if len eqtype 0 & (len < 0 | len > 0FFFFFFFFh)
        mov rdx, len
        _kv edx, len
    else if len eqtype 0
        mov edx, len
        _kv edx, len
    else
        mov edx, len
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
    if addr eq r8
    else if addr eq | addr eq 0
        xors r8d
    else if addr in <rregs>
        mov r8, addr
    else if addr eqtype 0 & _k_r8d = _ep & _v_r8d = addr
    else if addr eqtype 0
        mov r8d, addr
        _kv r8d, addr
    else
        mov r8d, addr
    end if
    if addrlen eq r9
    else if addrlen eq | addrlen eq 0
        xors r9d
    else if addrlen in <rregs>
        mov r9, addrlen
    else if addrlen eqtype 0 & _k_r9d = _ep & _v_r9d = addrlen
    else if addrlen eqtype 0 & addrlen >= -128 & addrlen <= 127
        pp addrlen, r9
        _kv r9d, addrlen
    else if addrlen eqtype 0 & (addrlen < 0 | addrlen > 0FFFFFFFFh)
        mov r9, addrlen
        _kv r9d, addrlen
    else if addrlen eqtype 0
        mov r9d, addrlen
        _kv r9d, addrlen
    else
        mov r9d, addrlen
    end if
    pp 44, rax
    syscall
}
