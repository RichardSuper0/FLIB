macro delete_module name_user, flags {
    if name_user eq rdi
    else if name_user eq | name_user eq 0
        xors edi
    else if name_user in <rregs>
        mov rdi, name_user
    else if name_user eqtype 0 & _k_edi = _ep & _v_edi = name_user
    else if name_user eqtype 0
        mov edi, name_user
        _kv edi, name_user
    else
        mov edi, name_user
    end if
    if flags eq rsi
    else if flags eq | flags eq 0
        xors esi
    else if flags in <rregs>
        mov rsi, flags
    else if flags eqtype 0 & _k_esi = _ep & _v_esi = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rsi
        _kv esi, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rsi, flags
        _kv esi, flags
    else if flags eqtype 0
        mov esi, flags
        _kv esi, flags
    else
        mov esi, flags
    end if
    xors eax
    mov al, 176
    syscall
}
