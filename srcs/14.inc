macro rt_sigprocmask how, set, oset, sigsetsize {
    if how eq rdi
    else if how eq | how eq 0
        xors edi
    else if how in <rregs>
        mov rdi, how
    else if how eqtype 0 & _k_edi = _ep & _v_edi = how
    else if how eqtype 0 & how >= -128 & how <= 127
        pp how, rdi
        _kv edi, how
    else if how eqtype 0 & (how < 0 | how > 0FFFFFFFFh)
        mov rdi, how
        _kv edi, how
    else if how eqtype 0
        mov edi, how
        _kv edi, how
    else
        mov edi, how
    end if
    if set eq rsi
    else if set eq | set eq 0
        xors esi
    else if set in <rregs>
        mov rsi, set
    else if set eqtype 0 & _k_esi = _ep & _v_esi = set
    else if set eqtype 0
        mov esi, set
        _kv esi, set
    else
        mov esi, set
    end if
    if oset eq rdx
    else if oset eq | oset eq 0
        xors edx
    else if oset in <rregs>
        mov rdx, oset
    else if oset eqtype 0 & _k_edx = _ep & _v_edx = oset
    else if oset eqtype 0
        mov edx, oset
        _kv edx, oset
    else
        mov edx, oset
    end if
    if sigsetsize eq r10
    else if sigsetsize eq | sigsetsize eq 0
        xors r10d
    else if sigsetsize in <rregs>
        mov r10, sigsetsize
    else if sigsetsize eqtype 0 & _k_r10d = _ep & _v_r10d = sigsetsize
    else if sigsetsize eqtype 0 & sigsetsize >= -128 & sigsetsize <= 127
        pp sigsetsize, r10
        _kv r10d, sigsetsize
    else if sigsetsize eqtype 0 & (sigsetsize < 0 | sigsetsize > 0FFFFFFFFh)
        mov r10, sigsetsize
        _kv r10d, sigsetsize
    else if sigsetsize eqtype 0
        mov r10d, sigsetsize
        _kv r10d, sigsetsize
    else
        mov r10d, sigsetsize
    end if
    pp 14, rax
    syscall
}
