macro clone flags, stack, ptid, ctid, tls {
    if flags eq rdi
    else if flags eq | flags eq 0
        xors edi
    else if flags in <rregs>
        mov rdi, flags
    else if flags eqtype 0 & _k_edi = _ep & _v_edi = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rdi
        _kv edi, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rdi, flags
        _kv edi, flags
    else if flags eqtype 0
        mov edi, flags
        _kv edi, flags
    else
        mov edi, flags
    end if
    if stack eq rsi
    else if stack eq | stack eq 0
        xors esi
    else if stack in <rregs>
        mov rsi, stack
    else if stack eqtype 0 & _k_esi = _ep & _v_esi = stack
    else if stack eqtype 0
        mov esi, stack
        _kv esi, stack
    else
        mov esi, stack
    end if
    if ptid eq rdx
    else if ptid eq | ptid eq 0
        xors edx
    else if ptid in <rregs>
        mov rdx, ptid
    else if ptid eqtype 0 & _k_edx = _ep & _v_edx = ptid
    else if ptid eqtype 0
        mov edx, ptid
        _kv edx, ptid
    else
        mov edx, ptid
    end if
    if ctid eq r10
    else if ctid eq | ctid eq 0
        xors r10d
    else if ctid in <rregs>
        mov r10, ctid
    else if ctid eqtype 0 & _k_r10d = _ep & _v_r10d = ctid
    else if ctid eqtype 0
        mov r10d, ctid
        _kv r10d, ctid
    else
        mov r10d, ctid
    end if
    if tls eq r8
    else if tls eq | tls eq 0
        xors r8d
    else if tls in <rregs>
        mov r8, tls
    else if tls eqtype 0 & _k_r8d = _ep & _v_r8d = tls
    else if tls eqtype 0 & tls >= -128 & tls <= 127
        pp tls, r8
        _kv r8d, tls
    else if tls eqtype 0 & (tls < 0 | tls > 0FFFFFFFFh)
        mov r8, tls
        _kv r8d, tls
    else if tls eqtype 0
        mov r8d, tls
        _kv r8d, tls
    else
        mov r8d, tls
    end if
    pp 56, rax
    syscall
}
