macro poll fds, nfds, timeout {
    if fds eq rdi
    else if fds eq | fds eq 0
        xors edi
    else if fds in <rregs>
        mov rdi, fds
    else
        mov edi, fds
    end if
    if nfds eq rsi
    else if nfds eq | nfds eq 0
        xors esi
    else if nfds in <rregs>
        mov rsi, nfds
    else if nfds eqtype 0 & nfds >= -128 & nfds <= 127
        pp nfds, rsi
    else if nfds eqtype 0 & (nfds < 0 | nfds > 0FFFFFFFFh)
        mov rsi, nfds
    else
        mov esi, nfds
    end if
    if timeout eq rdx
    else if timeout eq | timeout eq 0
        xors edx
    else if timeout in <rregs>
        mov rdx, timeout
    else if timeout eqtype 0 & timeout >= -128 & timeout <= 127
        pp timeout, rdx
    else if timeout eqtype 0 & (timeout < 0 | timeout > 0FFFFFFFFh)
        mov rdx, timeout
    else
        mov edx, timeout
    end if
    pp 7, rax
    syscall
}
