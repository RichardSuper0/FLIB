macro futex_requeue waiters, flags, nr_wake, nr_requeue {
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
    if flags eq rsi
    else if flags eq | flags eq 0
        xors esi
    else if flags in <rregs>
        mov rsi, flags
    else if flags eqtype 0 & _k_esi = _ep & _v_esi = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rsi
        _kv esi, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rsi, flags
        _kv esi, flags
    else if flags eqtype 0
        mov esi, flags
        _kv esi, flags
    else
        mov esi, flags
    end if
    if nr_wake eq rdx
    else if nr_wake eq | nr_wake eq 0
        xors edx
    else if nr_wake in <rregs>
        mov rdx, nr_wake
    else if nr_wake eqtype 0 & _k_edx = _ep & _v_edx = nr_wake
    else if nr_wake eqtype 0 & nr_wake >= -128 & nr_wake <= 127
        pp nr_wake, rdx
        _kv edx, nr_wake
    else if nr_wake eqtype 0 & (nr_wake < 0 | nr_wake > 0FFFFFFFFh)
        mov rdx, nr_wake
        _kv edx, nr_wake
    else if nr_wake eqtype 0
        mov edx, nr_wake
        _kv edx, nr_wake
    else
        mov edx, nr_wake
    end if
    if nr_requeue eq r10
    else if nr_requeue eq | nr_requeue eq 0
        xors r10d
    else if nr_requeue in <rregs>
        mov r10, nr_requeue
    else if nr_requeue eqtype 0 & _k_r10d = _ep & _v_r10d = nr_requeue
    else if nr_requeue eqtype 0 & nr_requeue >= -128 & nr_requeue <= 127
        pp nr_requeue, r10
        _kv r10d, nr_requeue
    else if nr_requeue eqtype 0 & (nr_requeue < 0 | nr_requeue > 0FFFFFFFFh)
        mov r10, nr_requeue
        _kv r10d, nr_requeue
    else if nr_requeue eqtype 0
        mov r10d, nr_requeue
        _kv r10d, nr_requeue
    else
        mov r10d, nr_requeue
    end if
    mov eax, 456
    syscall
}
