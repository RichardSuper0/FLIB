macro recvmmsg fd, msg, vlen, flags, timeout {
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
    if msg eq rsi
    else if msg eq | msg eq 0
        xors esi
    else if msg in <rregs>
        mov rsi, msg
    else if msg eqtype 0 & _k_esi = _ep & _v_esi = msg
    else if msg eqtype 0
        mov esi, msg
        _kv esi, msg
    else
        mov esi, msg
    end if
    if vlen eq rdx
    else if vlen eq | vlen eq 0
        xors edx
    else if vlen in <rregs>
        mov rdx, vlen
    else if vlen eqtype 0 & _k_edx = _ep & _v_edx = vlen
    else if vlen eqtype 0 & vlen >= -128 & vlen <= 127
        pp vlen, rdx
        _kv edx, vlen
    else if vlen eqtype 0 & (vlen < 0 | vlen > 0FFFFFFFFh)
        mov rdx, vlen
        _kv edx, vlen
    else if vlen eqtype 0
        mov edx, vlen
        _kv edx, vlen
    else
        mov edx, vlen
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
    if timeout eq r8
    else if timeout eq | timeout eq 0
        xors r8d
    else if timeout in <rregs>
        mov r8, timeout
    else if timeout eqtype 0 & _k_r8d = _ep & _v_r8d = timeout
    else if timeout eqtype 0
        mov r8d, timeout
        _kv r8d, timeout
    else
        mov r8d, timeout
    end if
    mov eax, 299
    syscall
}
