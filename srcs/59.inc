macro execve file, argv, envp {
    if file eq rdi
    else if file eq | file eq 0
        xors edi
    else if file in <rregs>
        mov rdi, file
    else
        mov edi, file
    end if
    if argv eq rsi
    else if argv eq | argv eq 0
        xors esi
    else if argv in <rregs>
        mov rsi, argv
    else
        mov esi, argv
    end if
    if envp eq rdx
    else if envp eq | envp eq 0
        xors edx
    else if envp in <rregs>
        mov rdx, envp
    else
        mov edx, envp
    end if
    pp 59, rax
    syscall
}
