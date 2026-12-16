macro rt_sigsuspend unewset, sigsetsize {
    if unewset eq rdi
    else if unewset eq | unewset eq 0
        xors edi
    else if unewset in <rregs>
        mov rdi, unewset
    else if unewset eqtype 0 & _k_edi = _ep & _v_edi = unewset
    else if unewset eqtype 0
        mov edi, unewset
        _kv edi, unewset
    else
        mov edi, unewset
    end if
    if sigsetsize eq rsi
    else if sigsetsize eq | sigsetsize eq 0
        xors esi
    else if sigsetsize in <rregs>
        mov rsi, sigsetsize
    else if sigsetsize eqtype 0 & _k_esi = _ep & _v_esi = sigsetsize
    else if sigsetsize eqtype 0 & sigsetsize >= -128 & sigsetsize <= 127
        pp sigsetsize, rsi
        _kv esi, sigsetsize
    else if sigsetsize eqtype 0 & (sigsetsize < 0 | sigsetsize > 0FFFFFFFFh)
        mov rsi, sigsetsize
        _kv esi, sigsetsize
    else if sigsetsize eqtype 0
        mov esi, sigsetsize
        _kv esi, sigsetsize
    else
        mov esi, sigsetsize
    end if
    xors eax
    mov al, 130
    syscall
}
