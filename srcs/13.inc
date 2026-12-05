macro rt_sigaction sig, act, oact, sigsetsize {
    if sig eq rdi
    else if sig eq | sig eq 0
        xors edi
    else if sig in <rregs>
        mov rdi, sig
    else if sig eqtype 0 & sig >= -128 & sig <= 127
        pp sig, rdi
    else if sig eqtype 0 & (sig < 0 | sig > 0FFFFFFFFh)
        mov rdi, sig
    else
        mov edi, sig
    end if
    if act eq rsi
    else if act eq | act eq 0
        xors esi
    else if act in <rregs>
        mov rsi, act
    else
        mov esi, act
    end if
    if oact eq rdx
    else if oact eq | oact eq 0
        xors edx
    else if oact in <rregs>
        mov rdx, oact
    else
        mov edx, oact
    end if
    if sigsetsize eq r10
    else if sigsetsize eq | sigsetsize eq 0
        xors r10d
    else if sigsetsize in <rregs>
        mov r10, sigsetsize
    else if sigsetsize eqtype 0 & sigsetsize >= -128 & sigsetsize <= 127
        pp sigsetsize, r10
    else if sigsetsize eqtype 0 & (sigsetsize < 0 | sigsetsize > 0FFFFFFFFh)
        mov r10, sigsetsize
    else
        mov r10d, sigsetsize
    end if
    pp 13, rax
    syscall
}
