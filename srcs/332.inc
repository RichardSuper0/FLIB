macro statx dfd, file, flags, mask, buffer {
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
    if mask eq r10
    else if mask eq | mask eq 0
        xors r10d
    else if mask in <rregs>
        mov r10, mask
    else if mask eqtype 0 & mask >= -128 & mask <= 127
        pp mask, r10
    else if mask eqtype 0 & (mask < 0 | mask > 0FFFFFFFFh)
        mov r10, mask
    else
        mov r10d, mask
    end if
    if buffer eq r8
    else if buffer eq | buffer eq 0
        xors r8d
    else if buffer in <rregs>
        mov r8, buffer
    else
        mov r8d, buffer
    end if
    mov eax, 332
    syscall
}
