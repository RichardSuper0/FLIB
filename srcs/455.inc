macro futex_wait uaddr, val, mask, flags, timespec, clockid {
    if uaddr eq rdi
    else if uaddr eq | uaddr eq 0
        xors edi
    else if uaddr in <rregs>
        mov rdi, uaddr
    else if uaddr eqtype 0 & _k_edi = _ep & _v_edi = uaddr
    else if uaddr eqtype 0
        mov edi, uaddr
        _kv edi, uaddr
    else
        mov edi, uaddr
    end if
    if val eq rsi
    else if val eq | val eq 0
        xors esi
    else if val in <rregs>
        mov rsi, val
    else if val eqtype 0 & _k_esi = _ep & _v_esi = val
    else if val eqtype 0 & val >= -128 & val <= 127
        pp val, rsi
        _kv esi, val
    else if val eqtype 0 & (val < 0 | val > 0FFFFFFFFh)
        mov rsi, val
        _kv esi, val
    else if val eqtype 0
        mov esi, val
        _kv esi, val
    else
        mov esi, val
    end if
    if mask eq rdx
    else if mask eq | mask eq 0
        xors edx
    else if mask in <rregs>
        mov rdx, mask
    else if mask eqtype 0 & _k_edx = _ep & _v_edx = mask
    else if mask eqtype 0 & mask >= -128 & mask <= 127
        pp mask, rdx
        _kv edx, mask
    else if mask eqtype 0 & (mask < 0 | mask > 0FFFFFFFFh)
        mov rdx, mask
        _kv edx, mask
    else if mask eqtype 0
        mov edx, mask
        _kv edx, mask
    else
        mov edx, mask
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
    if timespec eq r8
    else if timespec eq | timespec eq 0
        xors r8d
    else if timespec in <rregs>
        mov r8, timespec
    else if timespec eqtype 0 & _k_r8d = _ep & _v_r8d = timespec
    else if timespec eqtype 0
        mov r8d, timespec
        _kv r8d, timespec
    else
        mov r8d, timespec
    end if
    if clockid eq r9
    else if clockid eq | clockid eq 0
        xors r9d
    else if clockid in <rregs>
        mov r9, clockid
    else if clockid eqtype 0 & _k_r9d = _ep & _v_r9d = clockid
    else if clockid eqtype 0 & clockid >= -128 & clockid <= 127
        pp clockid, r9
        _kv r9d, clockid
    else if clockid eqtype 0 & (clockid < 0 | clockid > 0FFFFFFFFh)
        mov r9, clockid
        _kv r9d, clockid
    else if clockid eqtype 0
        mov r9d, clockid
        _kv r9d, clockid
    else
        mov r9d, clockid
    end if
    mov eax, 455
    syscall
}
