macro prlimit64 pid, resource, new_rlim, old_rlim {
    if pid eq rdi
    else if pid eq | pid eq 0
        xors edi
    else if pid in <rregs>
        mov rdi, pid
    else if pid eqtype 0 & _k_edi = _ep & _v_edi = pid
    else if pid eqtype 0 & pid >= -128 & pid <= 127
        pp pid, rdi
        _kv edi, pid
    else if pid eqtype 0 & (pid < 0 | pid > 0FFFFFFFFh)
        mov rdi, pid
        _kv edi, pid
    else if pid eqtype 0
        mov edi, pid
        _kv edi, pid
    else
        mov edi, pid
    end if
    if resource eq rsi
    else if resource eq | resource eq 0
        xors esi
    else if resource in <rregs>
        mov rsi, resource
    else if resource eqtype 0 & _k_esi = _ep & _v_esi = resource
    else if resource eqtype 0 & resource >= -128 & resource <= 127
        pp resource, rsi
        _kv esi, resource
    else if resource eqtype 0 & (resource < 0 | resource > 0FFFFFFFFh)
        mov rsi, resource
        _kv esi, resource
    else if resource eqtype 0
        mov esi, resource
        _kv esi, resource
    else
        mov esi, resource
    end if
    if new_rlim eq rdx
    else if new_rlim eq | new_rlim eq 0
        xors edx
    else if new_rlim in <rregs>
        mov rdx, new_rlim
    else if new_rlim eqtype 0 & _k_edx = _ep & _v_edx = new_rlim
    else if new_rlim eqtype 0
        mov edx, new_rlim
        _kv edx, new_rlim
    else
        mov edx, new_rlim
    end if
    if old_rlim eq r10
    else if old_rlim eq | old_rlim eq 0
        xors r10d
    else if old_rlim in <rregs>
        mov r10, old_rlim
    else if old_rlim eqtype 0 & _k_r10d = _ep & _v_r10d = old_rlim
    else if old_rlim eqtype 0
        mov r10d, old_rlim
        _kv r10d, old_rlim
    else
        mov r10d, old_rlim
    end if
    mov eax, 302
    syscall
}
