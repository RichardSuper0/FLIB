macro setrlimit resource, rlim {
    if resource eq rdi
    else if resource eq | resource eq 0
        xors edi
    else if resource in <rregs>
        mov rdi, resource
    else if resource eqtype 0 & _k_edi = _ep & _v_edi = resource
    else if resource eqtype 0 & resource >= -128 & resource <= 127
        pp resource, rdi
        _kv edi, resource
    else if resource eqtype 0 & (resource < 0 | resource > 0FFFFFFFFh)
        mov rdi, resource
        _kv edi, resource
    else if resource eqtype 0
        mov edi, resource
        _kv edi, resource
    else
        mov edi, resource
    end if
    if rlim eq rsi
    else if rlim eq | rlim eq 0
        xors esi
    else if rlim in <rregs>
        mov rsi, rlim
    else if rlim eqtype 0 & _k_esi = _ep & _v_esi = rlim
    else if rlim eqtype 0
        mov esi, rlim
        _kv esi, rlim
    else
        mov esi, rlim
    end if
    xors eax
    mov al, 160
    syscall
}
