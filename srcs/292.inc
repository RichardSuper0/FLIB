macro dup3 oldfd, newfd, flags {
    if oldfd eq rdi
    else if oldfd eq | oldfd eq 0
        xors edi
    else if oldfd in <rregs>
        mov rdi, oldfd
    else if oldfd eqtype 0 & oldfd >= -128 & oldfd <= 127
        pp oldfd, rdi
    else if oldfd eqtype 0 & (oldfd < 0 | oldfd > 0FFFFFFFFh)
        mov rdi, oldfd
    else
        mov edi, oldfd
    end if
    if newfd eq rsi
    else if newfd eq | newfd eq 0
        xors esi
    else if newfd in <rregs>
        mov rsi, newfd
    else if newfd eqtype 0 & newfd >= -128 & newfd <= 127
        pp newfd, rsi
    else if newfd eqtype 0 & (newfd < 0 | newfd > 0FFFFFFFFh)
        mov rsi, newfd
    else
        mov esi, newfd
    end if
    if flags eq rdx
    else if flags eq | flags eq 0
        xors edx
    else if flags in <rregs>
        mov rdx, flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rdx
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rdx, flags
    else
        mov edx, flags
    end if
    mov eax, 292
    syscall
}
