macro mount dev_name, dir_name, type, flags, data {
    if dev_name eq rdi
    else if dev_name eq | dev_name eq 0
        xors edi
    else if dev_name in <rregs>
        mov rdi, dev_name
    else
        mov edi, dev_name
    end if
    if dir_name eq rsi
    else if dir_name eq | dir_name eq 0
        xors esi
    else if dir_name in <rregs>
        mov rsi, dir_name
    else
        mov esi, dir_name
    end if
    if type eq rdx
    else if type eq | type eq 0
        xors edx
    else if type in <rregs>
        mov rdx, type
    else
        mov edx, type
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
    if data eq r8
    else if data eq | data eq 0
        xors r8d
    else if data in <rregs>
        mov r8, data
    else
        mov r8d, data
    end if
    mov eax, 165
    syscall
}
