macro rt_sigpending set, sigsetsize {
    if set eq rdi
    else if set eq | set eq 0
        xors edi
    else if set in <rregs>
        mov rdi, set
    else if set eqtype 0 & _k_edi = _ep & _v_edi = set
    else if set eqtype 0
        mov edi, set
        _kv edi, set
    else
        mov edi, set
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
    pp 127, rax
    syscall
}
