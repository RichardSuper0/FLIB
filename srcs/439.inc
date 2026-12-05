macro faccessat2 dfd, file, mode, flags {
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
    if mode eq rdx
    else if mode eq | mode eq 0
        xors edx
    else if mode in <rregs>
        mov rdx, mode
    else if mode eqtype 0 & mode >= -128 & mode <= 127
        pp mode, rdx
    else if mode eqtype 0 & (mode < 0 | mode > 0FFFFFFFFh)
        mov rdx, mode
    else
        mov edx, mode
    end if
    if flags eq r10
    else if flags eq | flags eq 0
        xors r10d
    else if flags in <rregs>
        mov r10, flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r10
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r10, flags
    else
        mov r10d, flags
    end if
    mov eax, 439
    syscall
}
