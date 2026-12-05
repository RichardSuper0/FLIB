macro openat dfd, file, flags, mode {
    if dfd eq rdi
    else if dfd eq | dfd eq 0
        xors edi
    else if dfd in <rregs>
        mov rdi, dfd
    else if dfd eqtype 0 & dfd >= -128 & dfd <= 127
        pp dfd, rdi
    else if dfd eqtype 0 & (dfd < 0 | dfd > 0FFFFFFFFh)
        mov rdi, dfd
    else
        mov edi, dfd
    end if
    if file eq rsi
    else if file eq | file eq 0
        xors esi
    else if file in <rregs>
        mov rsi, file
    else
        mov esi, file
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
    if mode eq r10
    else if mode eq | mode eq 0
        xors r10d
    else if mode in <rregs>
        mov r10, mode
    else if mode eqtype 0 & mode >= -128 & mode <= 127
        pp mode, r10
    else if mode eqtype 0 & (mode < 0 | mode > 0FFFFFFFFh)
        mov r10, mode
    else
        mov r10d, mode
    end if
    mov eax, 257
    syscall
}
