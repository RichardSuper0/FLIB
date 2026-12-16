macro pipe2 fds, flags {
    if fds eq rdi
    else if fds eq | fds eq 0
        xors edi
    else if fds in <rregs>
        mov rdi, fds
    else if fds eqtype 0 & _k_edi = _ep & _v_edi = fds
    else if fds eqtype 0
        mov edi, fds
        _kv edi, fds
    else
        mov edi, fds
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
    mov eax, 293
    syscall
}
