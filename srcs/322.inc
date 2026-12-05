macro execveat dfd, file, argv, envp, flags {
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
    if argv eq rdx
    else if argv eq | argv eq 0
        xors edx
    else if argv in <rregs>
        mov rdx, argv
    else
        mov edx, argv
    end if
    if envp eq r10
    else if envp eq | envp eq 0
        xors r10d
    else if envp in <rregs>
        mov r10, envp
    else
        mov r10d, envp
    end if
    if flags eq r8
    else if flags eq | flags eq 0
        xors r8d
    else if flags in <rregs>
        mov r8, flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r8
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r8, flags
    else
        mov r8d, flags
    end if
    mov eax, 322
    syscall
}
