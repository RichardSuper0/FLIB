macro pidfd_open pid, flags {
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
    mov eax, 434
    syscall
}
