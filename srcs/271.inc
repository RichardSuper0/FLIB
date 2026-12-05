macro ppoll ufds, nfds, tsp, sigmask, sigsetsize {
    if ufds eq rdi
    else if ufds eq | ufds eq 0
        xors edi
    else if ufds in <rregs>
        mov rdi, ufds
    else
        mov edi, ufds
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
    if tsp eq rdx
    else if tsp eq | tsp eq 0
        xors edx
    else if tsp in <rregs>
        mov rdx, tsp
    else
        mov edx, tsp
    end if
    if sigmask eq r10
    else if sigmask eq | sigmask eq 0
        xors r10d
    else if sigmask in <rregs>
        mov r10, sigmask
    else
        mov r10d, sigmask
    end if
    if sigsetsize eq r8
    else if sigsetsize eq | sigsetsize eq 0
        xors r8d
    else if sigsetsize in <rregs>
        mov r8, sigsetsize
    else if sigsetsize eqtype 0 & sigsetsize >= -128 & sigsetsize <= 127
        pp sigsetsize, r8
    else if sigsetsize eqtype 0 & (sigsetsize < 0 | sigsetsize > 0FFFFFFFFh)
        mov r8, sigsetsize
    else
        mov r8d, sigsetsize
    end if
    mov eax, 271
    syscall
}
