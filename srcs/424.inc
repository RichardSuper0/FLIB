macro pidfd_send_signal pidfd, sig, info, flags {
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
    if sig eq rsi
    else if sig eq | sig eq 0
        xors esi
    else if sig in <rregs>
        mov rsi, sig
    else if sig eqtype 0 & _k_esi = _ep & _v_esi = sig
    else if sig eqtype 0 & sig >= -128 & sig <= 127
        pp sig, rsi
        _kv esi, sig
    else if sig eqtype 0 & (sig < 0 | sig > 0FFFFFFFFh)
        mov rsi, sig
        _kv esi, sig
    else if sig eqtype 0
        mov esi, sig
        _kv esi, sig
    else
        mov esi, sig
    end if
    if info eq rdx
    else if info eq | info eq 0
        xors edx
    else if info in <rregs>
        mov rdx, info
    else if info eqtype 0 & _k_edx = _ep & _v_edx = info
    else if info eqtype 0
        mov edx, info
        _kv edx, info
    else
        mov edx, info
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
    mov eax, 424
    syscall
}
