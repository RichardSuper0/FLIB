macro execveat dfd, file, argv, envp, flags {
    if dfd eq rdi
    else if dfd eq | dfd eq 0
        xors edi
    else if dfd in <rregs>
        mov rdi, dfd
    else if dfd eqtype 0 & _k_edi = _ep & _v_edi = dfd
    else if dfd eqtype 0 & dfd >= -128 & dfd <= 127
        pp dfd, rdi
        _kv edi, dfd
    else if dfd eqtype 0 & (dfd < 0 | dfd > 0FFFFFFFFh)
        mov rdi, dfd
        _kv edi, dfd
    else if dfd eqtype 0
        mov edi, dfd
        _kv edi, dfd
    else
        mov edi, dfd
    end if
    if file eq rsi
    else if file eq | file eq 0
        xors esi
    else if file in <rregs>
        mov rsi, file
    else if file eqtype 0 & _k_esi = _ep & _v_esi = file
    else if file eqtype 0
        mov esi, file
        _kv esi, file
    else
        mov esi, file
    end if
    if argv eq rdx
    else if argv eq | argv eq 0
        xors edx
    else if argv in <rregs>
        mov rdx, argv
    else if argv eqtype 0 & _k_edx = _ep & _v_edx = argv
    else if argv eqtype 0
        mov edx, argv
        _kv edx, argv
    else
        mov edx, argv
    end if
    if envp eq r10
    else if envp eq | envp eq 0
        xors r10d
    else if envp in <rregs>
        mov r10, envp
    else if envp eqtype 0 & _k_r10d = _ep & _v_r10d = envp
    else if envp eqtype 0
        mov r10d, envp
        _kv r10d, envp
    else
        mov r10d, envp
    end if
    if flags eq r8
    else if flags eq | flags eq 0
        xors r8d
    else if flags in <rregs>
        mov r8, flags
    else if flags eqtype 0 & _k_r8d = _ep & _v_r8d = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r8
        _kv r8d, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r8, flags
        _kv r8d, flags
    else if flags eqtype 0
        mov r8d, flags
        _kv r8d, flags
    else
        mov r8d, flags
    end if
    mov eax, 322
    syscall
}
