macro lsm_list_modules ids, size, flags {
    if ids eq rdi
    else if ids eq | ids eq 0
        xors edi
    else if ids in <rregs>
        mov rdi, ids
    else if ids eqtype 0 & _k_edi = _ep & _v_edi = ids
    else if ids eqtype 0
        mov edi, ids
        _kv edi, ids
    else
        mov edi, ids
    end if
    if size eq rsi
    else if size eq | size eq 0
        xors esi
    else if size in <rregs>
        mov rsi, size
    else if size eqtype 0 & _k_esi = _ep & _v_esi = size
    else if size eqtype 0
        mov esi, size
        _kv esi, size
    else
        mov esi, size
    end if
    if flags eq rdx
    else if flags eq | flags eq 0
        xors edx
    else if flags in <rregs>
        mov rdx, flags
    else if flags eqtype 0 & _k_edx = _ep & _v_edx = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rdx
        _kv edx, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rdx, flags
        _kv edx, flags
    else if flags eqtype 0
        mov edx, flags
        _kv edx, flags
    else
        mov edx, flags
    end if
    mov eax, 461
    syscall
}
