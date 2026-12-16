macro ppoll ufds, nfds, tsp, sigmask, sigsetsize {
    if ufds eq rdi
    else if ufds eq | ufds eq 0
        xors edi
    else if ufds in <rregs>
        mov rdi, ufds
    else if ufds eqtype 0 & _k_edi = _ep & _v_edi = ufds
    else if ufds eqtype 0
        mov edi, ufds
        _kv edi, ufds
    else
        mov edi, ufds
    end if
    if nfds eq rsi
    else if nfds eq | nfds eq 0
        xors esi
    else if nfds in <rregs>
        mov rsi, nfds
    else if nfds eqtype 0 & _k_esi = _ep & _v_esi = nfds
    else if nfds eqtype 0 & nfds >= -128 & nfds <= 127
        pp nfds, rsi
        _kv esi, nfds
    else if nfds eqtype 0 & (nfds < 0 | nfds > 0FFFFFFFFh)
        mov rsi, nfds
        _kv esi, nfds
    else if nfds eqtype 0
        mov esi, nfds
        _kv esi, nfds
    else
        mov esi, nfds
    end if
    if tsp eq rdx
    else if tsp eq | tsp eq 0
        xors edx
    else if tsp in <rregs>
        mov rdx, tsp
    else if tsp eqtype 0 & _k_edx = _ep & _v_edx = tsp
    else if tsp eqtype 0
        mov edx, tsp
        _kv edx, tsp
    else
        mov edx, tsp
    end if
    if sigmask eq r10
    else if sigmask eq | sigmask eq 0
        xors r10d
    else if sigmask in <rregs>
        mov r10, sigmask
    else if sigmask eqtype 0 & _k_r10d = _ep & _v_r10d = sigmask
    else if sigmask eqtype 0
        mov r10d, sigmask
        _kv r10d, sigmask
    else
        mov r10d, sigmask
    end if
    if sigsetsize eq r8
    else if sigsetsize eq | sigsetsize eq 0
        xors r8d
    else if sigsetsize in <rregs>
        mov r8, sigsetsize
    else if sigsetsize eqtype 0 & _k_r8d = _ep & _v_r8d = sigsetsize
    else if sigsetsize eqtype 0 & sigsetsize >= -128 & sigsetsize <= 127
        pp sigsetsize, r8
        _kv r8d, sigsetsize
    else if sigsetsize eqtype 0 & (sigsetsize < 0 | sigsetsize > 0FFFFFFFFh)
        mov r8, sigsetsize
        _kv r8d, sigsetsize
    else if sigsetsize eqtype 0
        mov r8d, sigsetsize
        _kv r8d, sigsetsize
    else
        mov r8d, sigsetsize
    end if
    mov eax, 271
    syscall
}
