macro select nfds, readfds, writefds, exceptfds, timeout {
    if nfds eq rdi
    else if nfds eq | nfds eq 0
        xors edi
    else if nfds in <rregs>
        mov rdi, nfds
    else if nfds eqtype 0 & _k_edi = _ep & _v_edi = nfds
    else if nfds eqtype 0 & nfds >= -128 & nfds <= 127
        pp nfds, rdi
        _kv edi, nfds
    else if nfds eqtype 0 & (nfds < 0 | nfds > 0FFFFFFFFh)
        mov rdi, nfds
        _kv edi, nfds
    else if nfds eqtype 0
        mov edi, nfds
        _kv edi, nfds
    else
        mov edi, nfds
    end if
    if readfds eq rsi
    else if readfds eq | readfds eq 0
        xors esi
    else if readfds in <rregs>
        mov rsi, readfds
    else if readfds eqtype 0 & _k_esi = _ep & _v_esi = readfds
    else if readfds eqtype 0
        mov esi, readfds
        _kv esi, readfds
    else
        mov esi, readfds
    end if
    if writefds eq rdx
    else if writefds eq | writefds eq 0
        xors edx
    else if writefds in <rregs>
        mov rdx, writefds
    else if writefds eqtype 0 & _k_edx = _ep & _v_edx = writefds
    else if writefds eqtype 0
        mov edx, writefds
        _kv edx, writefds
    else
        mov edx, writefds
    end if
    if exceptfds eq r10
    else if exceptfds eq | exceptfds eq 0
        xors r10d
    else if exceptfds in <rregs>
        mov r10, exceptfds
    else if exceptfds eqtype 0 & _k_r10d = _ep & _v_r10d = exceptfds
    else if exceptfds eqtype 0
        mov r10d, exceptfds
        _kv r10d, exceptfds
    else
        mov r10d, exceptfds
    end if
    if timeout eq r8
    else if timeout eq | timeout eq 0
        xors r8d
    else if timeout in <rregs>
        mov r8, timeout
    else if timeout eqtype 0 & _k_r8d = _ep & _v_r8d = timeout
    else if timeout eqtype 0
        mov r8d, timeout
        _kv r8d, timeout
    else
        mov r8d, timeout
    end if
    pp 23, rax
    syscall
}
