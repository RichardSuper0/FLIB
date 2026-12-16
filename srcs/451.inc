macro cachestat fd, cstat_range, cstat, flags {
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
    if cstat_range eq rsi
    else if cstat_range eq | cstat_range eq 0
        xors esi
    else if cstat_range in <rregs>
        mov rsi, cstat_range
    else if cstat_range eqtype 0 & _k_esi = _ep & _v_esi = cstat_range
    else if cstat_range eqtype 0
        mov esi, cstat_range
        _kv esi, cstat_range
    else
        mov esi, cstat_range
    end if
    if cstat eq rdx
    else if cstat eq | cstat eq 0
        xors edx
    else if cstat in <rregs>
        mov rdx, cstat
    else if cstat eqtype 0 & _k_edx = _ep & _v_edx = cstat
    else if cstat eqtype 0
        mov edx, cstat
        _kv edx, cstat
    else
        mov edx, cstat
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
    mov eax, 451
    syscall
}
