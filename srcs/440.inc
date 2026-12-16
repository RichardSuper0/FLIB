macro process_madvise pidfd, vec, vlen, behavior, flags {
    if pidfd eq rdi
    else if pidfd eq | pidfd eq 0
        xors edi
    else if pidfd in <rregs>
        mov rdi, pidfd
    else if pidfd eqtype 0 & _k_edi = _ep & _v_edi = pidfd
    else if pidfd eqtype 0 & pidfd >= -128 & pidfd <= 127
        pp pidfd, rdi
        _kv edi, pidfd
    else if pidfd eqtype 0 & (pidfd < 0 | pidfd > 0FFFFFFFFh)
        mov rdi, pidfd
        _kv edi, pidfd
    else if pidfd eqtype 0
        mov edi, pidfd
        _kv edi, pidfd
    else
        mov edi, pidfd
    end if
    if vec eq rsi
    else if vec eq | vec eq 0
        xors esi
    else if vec in <rregs>
        mov rsi, vec
    else if vec eqtype 0 & _k_esi = _ep & _v_esi = vec
    else if vec eqtype 0
        mov esi, vec
        _kv esi, vec
    else
        mov esi, vec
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
    if behavior eq r10
    else if behavior eq | behavior eq 0
        xors r10d
    else if behavior in <rregs>
        mov r10, behavior
    else if behavior eqtype 0 & _k_r10d = _ep & _v_r10d = behavior
    else if behavior eqtype 0 & behavior >= -128 & behavior <= 127
        pp behavior, r10
        _kv r10d, behavior
    else if behavior eqtype 0 & (behavior < 0 | behavior > 0FFFFFFFFh)
        mov r10, behavior
        _kv r10d, behavior
    else if behavior eqtype 0
        mov r10d, behavior
        _kv r10d, behavior
    else
        mov r10d, behavior
    end if
    if flags eq r8
    else if flags eq | flags eq 0
        xors r8d
    else if flags in <rregs>
        mov r8, flags
    else if flags eqtype 0 & _k_r8d = _ep & _v_r8d = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r8
        _kv r8d, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r8, flags
        _kv r8d, flags
    else if flags eqtype 0
        mov r8d, flags
        _kv r8d, flags
    else
        mov r8d, flags
    end if
    mov eax, 440
    syscall
}
