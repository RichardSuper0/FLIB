macro poll fds, nfds, timeout {
    if fds eq rdi
    else if fds eq | fds eq 0
        xors edi
    else if fds in <rregs>
        mov rdi, fds
    else if fds eqtype 0 & _k_edi = _ep & _v_edi = fds
    else if fds eqtype 0
        mov edi, fds
        _kv edi, fds
    else
        mov edi, fds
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
    if timeout eq rdx
    else if timeout eq | timeout eq 0
        xors edx
    else if timeout in <rregs>
        mov rdx, timeout
    else if timeout eqtype 0 & _k_edx = _ep & _v_edx = timeout
    else if timeout eqtype 0 & timeout >= -128 & timeout <= 127
        pp timeout, rdx
        _kv edx, timeout
    else if timeout eqtype 0 & (timeout < 0 | timeout > 0FFFFFFFFh)
        mov rdx, timeout
        _kv edx, timeout
    else if timeout eqtype 0
        mov edx, timeout
        _kv edx, timeout
    else
        mov edx, timeout
    end if
    pp 7, rax
    syscall
}
