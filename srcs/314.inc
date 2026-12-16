macro sched_setattr pid, attr, flags {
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
    if attr eq rsi
    else if attr eq | attr eq 0
        xors esi
    else if attr in <rregs>
        mov rsi, attr
    else if attr eqtype 0 & _k_esi = _ep & _v_esi = attr
    else if attr eqtype 0
        mov esi, attr
        _kv esi, attr
    else
        mov esi, attr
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
    mov eax, 314
    syscall
}
