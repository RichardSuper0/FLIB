macro futex uaddr, op, val, utime_arg, uaddr2, val3 {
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
    if op eq rsi
    else if op eq | op eq 0
        xors esi
    else if op in <rregs>
        mov rsi, op
    else if op eqtype 0 & _k_esi = _ep & _v_esi = op
    else if op eqtype 0 & op >= -128 & op <= 127
        pp op, rsi
        _kv esi, op
    else if op eqtype 0 & (op < 0 | op > 0FFFFFFFFh)
        mov rsi, op
        _kv esi, op
    else if op eqtype 0
        mov esi, op
        _kv esi, op
    else
        mov esi, op
    end if
    if val eq rdx
    else if val eq | val eq 0
        xors edx
    else if val in <rregs>
        mov rdx, val
    else if val eqtype 0 & _k_edx = _ep & _v_edx = val
    else if val eqtype 0 & val >= -128 & val <= 127
        pp val, rdx
        _kv edx, val
    else if val eqtype 0 & (val < 0 | val > 0FFFFFFFFh)
        mov rdx, val
        _kv edx, val
    else if val eqtype 0
        mov edx, val
        _kv edx, val
    else
        mov edx, val
    end if
    if utime_arg eq r10
    else if utime_arg eq | utime_arg eq 0
        xors r10d
    else if utime_arg in <rregs>
        mov r10, utime_arg
    else if utime_arg eqtype 0 & _k_r10d = _ep & _v_r10d = utime_arg
    else if utime_arg eqtype 0
        mov r10d, utime_arg
        _kv r10d, utime_arg
    else
        mov r10d, utime_arg
    end if
    if uaddr2 eq r8
    else if uaddr2 eq | uaddr2 eq 0
        xors r8d
    else if uaddr2 in <rregs>
        mov r8, uaddr2
    else if uaddr2 eqtype 0 & _k_r8d = _ep & _v_r8d = uaddr2
    else if uaddr2 eqtype 0
        mov r8d, uaddr2
        _kv r8d, uaddr2
    else
        mov r8d, uaddr2
    end if
    if val3 eq r9
    else if val3 eq | val3 eq 0
        xors r9d
    else if val3 in <rregs>
        mov r9, val3
    else if val3 eqtype 0 & _k_r9d = _ep & _v_r9d = val3
    else if val3 eqtype 0 & val3 >= -128 & val3 <= 127
        pp val3, r9
        _kv r9d, val3
    else if val3 eqtype 0 & (val3 < 0 | val3 > 0FFFFFFFFh)
        mov r9, val3
        _kv r9d, val3
    else if val3 eqtype 0
        mov r9d, val3
        _kv r9d, val3
    else
        mov r9d, val3
    end if
    xors eax
    mov al, 202
    syscall
}
