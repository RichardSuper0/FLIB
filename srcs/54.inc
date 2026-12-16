macro setsockopt fd, level, optname, optval, optlen {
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
    if level eq rsi
    else if level eq | level eq 0
        xors esi
    else if level in <rregs>
        mov rsi, level
    else if level eqtype 0 & _k_esi = _ep & _v_esi = level
    else if level eqtype 0 & level >= -128 & level <= 127
        pp level, rsi
        _kv esi, level
    else if level eqtype 0 & (level < 0 | level > 0FFFFFFFFh)
        mov rsi, level
        _kv esi, level
    else if level eqtype 0
        mov esi, level
        _kv esi, level
    else
        mov esi, level
    end if
    if optname eq rdx
    else if optname eq | optname eq 0
        xors edx
    else if optname in <rregs>
        mov rdx, optname
    else if optname eqtype 0 & _k_edx = _ep & _v_edx = optname
    else if optname eqtype 0 & optname >= -128 & optname <= 127
        pp optname, rdx
        _kv edx, optname
    else if optname eqtype 0 & (optname < 0 | optname > 0FFFFFFFFh)
        mov rdx, optname
        _kv edx, optname
    else if optname eqtype 0
        mov edx, optname
        _kv edx, optname
    else
        mov edx, optname
    end if
    if optval eq r10
    else if optval eq | optval eq 0
        xors r10d
    else if optval in <rregs>
        mov r10, optval
    else if optval eqtype 0 & _k_r10d = _ep & _v_r10d = optval
    else if optval eqtype 0
        mov r10d, optval
        _kv r10d, optval
    else
        mov r10d, optval
    end if
    if optlen eq r8
    else if optlen eq | optlen eq 0
        xors r8d
    else if optlen in <rregs>
        mov r8, optlen
    else if optlen eqtype 0 & _k_r8d = _ep & _v_r8d = optlen
    else if optlen eqtype 0 & optlen >= -128 & optlen <= 127
        pp optlen, r8
        _kv r8d, optlen
    else if optlen eqtype 0 & (optlen < 0 | optlen > 0FFFFFFFFh)
        mov r8, optlen
        _kv r8d, optlen
    else if optlen eqtype 0
        mov r8d, optlen
        _kv r8d, optlen
    else
        mov r8d, optlen
    end if
    pp 54, rax
    syscall
}
