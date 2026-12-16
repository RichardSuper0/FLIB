macro fsopen fs_name, flags {
    if fs_name eq rdi
    else if fs_name eq | fs_name eq 0
        xors edi
    else if fs_name in <rregs>
        mov rdi, fs_name
    else if fs_name eqtype 0 & _k_edi = _ep & _v_edi = fs_name
    else if fs_name eqtype 0
        mov edi, fs_name
        _kv edi, fs_name
    else
        mov edi, fs_name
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
    mov eax, 430
    syscall
}
