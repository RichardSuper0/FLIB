macro setsockopt fd, level, optname, optval, optlen {
    if fd eq rdi
    else if fd eq | fd eq 0
        xors edi
    else if fd in <rregs>
        mov rdi, fd
    else if fd eqtype 0 & fd >= -128 & fd <= 127
        pp fd, rdi
    else if fd eqtype 0 & (fd < 0 | fd > 0FFFFFFFFh)
        mov rdi, fd
    else
        mov edi, fd
    end if
    if level eq rsi
    else if level eq | level eq 0
        xors esi
    else if level in <rregs>
        mov rsi, level
    else if level eqtype 0 & level >= -128 & level <= 127
        pp level, rsi
    else if level eqtype 0 & (level < 0 | level > 0FFFFFFFFh)
        mov rsi, level
    else
        mov esi, level
    end if
    if optname eq rdx
    else if optname eq | optname eq 0
        xors edx
    else if optname in <rregs>
        mov rdx, optname
    else if optname eqtype 0 & optname >= -128 & optname <= 127
        pp optname, rdx
    else if optname eqtype 0 & (optname < 0 | optname > 0FFFFFFFFh)
        mov rdx, optname
    else
        mov edx, optname
    end if
    if optval eq r10
    else if optval eq | optval eq 0
        xors r10d
    else if optval in <rregs>
        mov r10, optval
    else
        mov r10d, optval
    end if
    if optlen eq r8
    else if optlen eq | optlen eq 0
        xors r8d
    else if optlen in <rregs>
        mov r8, optlen
    else if optlen eqtype 0 & optlen >= -128 & optlen <= 127
        pp optlen, r8
    else if optlen eqtype 0 & (optlen < 0 | optlen > 0FFFFFFFFh)
        mov r8, optlen
    else
        mov r8d, optlen
    end if
    pp 54, rax
    syscall
}
