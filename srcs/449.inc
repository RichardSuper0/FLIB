macro futex_waitv waiters, nr_futexes, flags, timeout, clockid {
    if waiters eq rdi
    else if waiters eq | waiters eq 0
        xors edi
    else if waiters in <rregs>
        mov rdi, waiters
    else if waiters eqtype 0 & _k_edi = _ep & _v_edi = waiters
    else if waiters eqtype 0
        mov edi, waiters
        _kv edi, waiters
    else
        mov edi, waiters
    end if
    if nr_futexes eq rsi
    else if nr_futexes eq | nr_futexes eq 0
        xors esi
    else if nr_futexes in <rregs>
        mov rsi, nr_futexes
    else if nr_futexes eqtype 0 & _k_esi = _ep & _v_esi = nr_futexes
    else if nr_futexes eqtype 0 & nr_futexes >= -128 & nr_futexes <= 127
        pp nr_futexes, rsi
        _kv esi, nr_futexes
    else if nr_futexes eqtype 0 & (nr_futexes < 0 | nr_futexes > 0FFFFFFFFh)
        mov rsi, nr_futexes
        _kv esi, nr_futexes
    else if nr_futexes eqtype 0
        mov esi, nr_futexes
        _kv esi, nr_futexes
    else
        mov esi, nr_futexes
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
    if timeout eq r10
    else if timeout eq | timeout eq 0
        xors r10d
    else if timeout in <rregs>
        mov r10, timeout
    else if timeout eqtype 0 & _k_r10d = _ep & _v_r10d = timeout
    else if timeout eqtype 0
        mov r10d, timeout
        _kv r10d, timeout
    else
        mov r10d, timeout
    end if
    if clockid eq r8
    else if clockid eq | clockid eq 0
        xors r8d
    else if clockid in <rregs>
        mov r8, clockid
    else if clockid eqtype 0 & _k_r8d = _ep & _v_r8d = clockid
    else if clockid eqtype 0 & clockid >= -128 & clockid <= 127
        pp clockid, r8
        _kv r8d, clockid
    else if clockid eqtype 0 & (clockid < 0 | clockid > 0FFFFFFFFh)
        mov r8, clockid
        _kv r8d, clockid
    else if clockid eqtype 0
        mov r8d, clockid
        _kv r8d, clockid
    else
        mov r8d, clockid
    end if
    mov eax, 449
    syscall
}
