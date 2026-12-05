macro setrlimit resource, rlim {
    if resource eq rdi
    else if resource eq | resource eq 0
        xors edi
    else if resource in <rregs>
        mov rdi, resource
    else if resource eqtype 0 & resource >= -128 & resource <= 127
        pp resource, rdi
    else if resource eqtype 0 & (resource < 0 | resource > 0FFFFFFFFh)
        mov rdi, resource
    else
        mov edi, resource
    end if
    if rlim eq rsi
    else if rlim eq | rlim eq 0
        xors esi
    else if rlim in <rregs>
        mov rsi, rlim
    else
        mov esi, rlim
    end if
    mov eax, 160
    syscall
}
