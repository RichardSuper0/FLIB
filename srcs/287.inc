macro timerfd_gettime ufd, otmr {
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
    if otmr eq rsi
    else if otmr eq | otmr eq 0
        xors esi
    else if otmr in <rregs>
        mov rsi, otmr
    else if otmr eqtype 0 & _k_esi = _ep & _v_esi = otmr
    else if otmr eqtype 0
        mov esi, otmr
        _kv esi, otmr
    else
        mov esi, otmr
    end if
    mov eax, 287
    syscall
}
