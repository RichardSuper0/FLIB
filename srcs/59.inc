macro execve file, argv, envp {
    if file eq rdi
    else if file eq | file eq 0
        xors edi
    else if file in <rregs>
        mov rdi, file
    else if file eqtype 0 & _k_edi = _ep & _v_edi = file
    else if file eqtype 0
        mov edi, file
        _kv edi, file
    else
        mov edi, file
    end if
    if argv eq rsi
    else if argv eq | argv eq 0
        xors esi
    else if argv in <rregs>
        mov rsi, argv
    else if argv eqtype 0 & _k_esi = _ep & _v_esi = argv
    else if argv eqtype 0
        mov esi, argv
        _kv esi, argv
    else
        mov esi, argv
    end if
    if envp eq rdx
    else if envp eq | envp eq 0
        xors edx
    else if envp in <rregs>
        mov rdx, envp
    else if envp eqtype 0 & _k_edx = _ep & _v_edx = envp
    else if envp eqtype 0
        mov edx, envp
        _kv edx, envp
    else
        mov edx, envp
    end if
    pp 59, rax
    syscall
}
