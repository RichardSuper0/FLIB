macro rt_sigaction sig, act, oact, sigsetsize {
    if sig eq rdi
    else if sig eq | sig eq 0
        xors edi
    else if sig in <rregs>
        mov rdi, sig
    else if sig eqtype 0 & _k_edi = _ep & _v_edi = sig
    else if sig eqtype 0 & sig >= -128 & sig <= 127
        pp sig, rdi
        _kv edi, sig
    else if sig eqtype 0 & (sig < 0 | sig > 0FFFFFFFFh)
        mov rdi, sig
        _kv edi, sig
    else if sig eqtype 0
        mov edi, sig
        _kv edi, sig
    else
        mov edi, sig
    end if
    if act eq rsi
    else if act eq | act eq 0
        xors esi
    else if act in <rregs>
        mov rsi, act
    else if act eqtype 0 & _k_esi = _ep & _v_esi = act
    else if act eqtype 0
        mov esi, act
        _kv esi, act
    else
        mov esi, act
    end if
    if oact eq rdx
    else if oact eq | oact eq 0
        xors edx
    else if oact in <rregs>
        mov rdx, oact
    else if oact eqtype 0 & _k_edx = _ep & _v_edx = oact
    else if oact eqtype 0
        mov edx, oact
        _kv edx, oact
    else
        mov edx, oact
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
    pp 13, rax
    syscall
}
