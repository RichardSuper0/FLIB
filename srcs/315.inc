macro sched_getattr pid, attr, size, flags {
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
    if size eq rdx
    else if size eq | size eq 0
        xors edx
    else if size in <rregs>
        mov rdx, size
    else if size eqtype 0 & _k_edx = _ep & _v_edx = size
    else if size eqtype 0 & size >= -128 & size <= 127
        pp size, rdx
        _kv edx, size
    else if size eqtype 0 & (size < 0 | size > 0FFFFFFFFh)
        mov rdx, size
        _kv edx, size
    else if size eqtype 0
        mov edx, size
        _kv edx, size
    else
        mov edx, size
    end if
    if flags eq r10
    else if flags eq | flags eq 0
        xors r10d
    else if flags in <rregs>
        mov r10, flags
    else if flags eqtype 0 & _k_r10d = _ep & _v_r10d = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r10
        _kv r10d, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r10, flags
        _kv r10d, flags
    else if flags eqtype 0
        mov r10d, flags
        _kv r10d, flags
    else
        mov r10d, flags
    end if
    mov eax, 315
    syscall
}
