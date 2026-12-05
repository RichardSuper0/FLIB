macro prlimit64 pid, resource, new_rlim, old_rlim {
    if pid eq rdi
    else if pid eq | pid eq 0
        xors edi
    else if pid in <rregs>
        mov rdi, pid
    else if pid eqtype 0 & pid >= -128 & pid <= 127
        pp pid, rdi
    else if pid eqtype 0 & (pid < 0 | pid > 0FFFFFFFFh)
        mov rdi, pid
    else
        mov edi, pid
    end if
    if resource eq rsi
    else if resource eq | resource eq 0
        xors esi
    else if resource in <rregs>
        mov rsi, resource
    else if resource eqtype 0 & resource >= -128 & resource <= 127
        pp resource, rsi
    else if resource eqtype 0 & (resource < 0 | resource > 0FFFFFFFFh)
        mov rsi, resource
    else
        mov esi, resource
    end if
    if new_rlim eq rdx
    else if new_rlim eq | new_rlim eq 0
        xors edx
    else if new_rlim in <rregs>
        mov rdx, new_rlim
    else
        mov edx, new_rlim
    end if
    if old_rlim eq r10
    else if old_rlim eq | old_rlim eq 0
        xors r10d
    else if old_rlim in <rregs>
        mov r10, old_rlim
    else
        mov r10d, old_rlim
    end if
    mov eax, 302
    syscall
}
