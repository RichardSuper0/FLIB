macro futex_wake uaddr, mask, nr, flags {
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
    if mask eq rsi
    else if mask eq | mask eq 0
        xors esi
    else if mask in <rregs>
        mov rsi, mask
    else if mask eqtype 0 & _k_esi = _ep & _v_esi = mask
    else if mask eqtype 0 & mask >= -128 & mask <= 127
        pp mask, rsi
        _kv esi, mask
    else if mask eqtype 0 & (mask < 0 | mask > 0FFFFFFFFh)
        mov rsi, mask
        _kv esi, mask
    else if mask eqtype 0
        mov esi, mask
        _kv esi, mask
    else
        mov esi, mask
    end if
    if nr eq rdx
    else if nr eq | nr eq 0
        xors edx
    else if nr in <rregs>
        mov rdx, nr
    else if nr eqtype 0 & _k_edx = _ep & _v_edx = nr
    else if nr eqtype 0 & nr >= -128 & nr <= 127
        pp nr, rdx
        _kv edx, nr
    else if nr eqtype 0 & (nr < 0 | nr > 0FFFFFFFFh)
        mov rdx, nr
        _kv edx, nr
    else if nr eqtype 0
        mov edx, nr
        _kv edx, nr
    else
        mov edx, nr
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
    mov eax, 454
    syscall
}
