macro timerfd_settime ufd, flags, utmr, otmr {
    if ufd eq rdi
    else if ufd eq | ufd eq 0
        xors edi
    else if ufd in <rregs>
        mov rdi, ufd
    else if ufd eqtype 0 & _k_edi = _ep & _v_edi = ufd
    else if ufd eqtype 0 & ufd >= -128 & ufd <= 127
        pp ufd, rdi
        _kv edi, ufd
    else if ufd eqtype 0 & (ufd < 0 | ufd > 0FFFFFFFFh)
        mov rdi, ufd
        _kv edi, ufd
    else if ufd eqtype 0
        mov edi, ufd
        _kv edi, ufd
    else
        mov edi, ufd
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
    if utmr eq rdx
    else if utmr eq | utmr eq 0
        xors edx
    else if utmr in <rregs>
        mov rdx, utmr
    else if utmr eqtype 0 & _k_edx = _ep & _v_edx = utmr
    else if utmr eqtype 0
        mov edx, utmr
        _kv edx, utmr
    else
        mov edx, utmr
    end if
    if otmr eq r10
    else if otmr eq | otmr eq 0
        xors r10d
    else if otmr in <rregs>
        mov r10, otmr
    else if otmr eqtype 0 & _k_r10d = _ep & _v_r10d = otmr
    else if otmr eqtype 0
        mov r10d, otmr
        _kv r10d, otmr
    else
        mov r10d, otmr
    end if
    mov eax, 286
    syscall
}
