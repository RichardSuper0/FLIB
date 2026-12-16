macro timerfd_create clockid, flags {
    if clockid eq rdi
    else if clockid eq | clockid eq 0
        xors edi
    else if clockid in <rregs>
        mov rdi, clockid
    else if clockid eqtype 0 & _k_edi = _ep & _v_edi = clockid
    else if clockid eqtype 0 & clockid >= -128 & clockid <= 127
        pp clockid, rdi
        _kv edi, clockid
    else if clockid eqtype 0 & (clockid < 0 | clockid > 0FFFFFFFFh)
        mov rdi, clockid
        _kv edi, clockid
    else if clockid eqtype 0
        mov edi, clockid
        _kv edi, clockid
    else
        mov edi, clockid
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
    mov eax, 283
    syscall
}
