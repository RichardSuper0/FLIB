macro rt_sigprocmask how, set, oset, sigsetsize {
    if how eq rdi
    else if how eq | how eq 0
        xors edi
    else if how in <rregs>
        mov rdi, how
    else if how eqtype 0 & how >= -128 & how <= 127
        pp how, rdi
    else if how eqtype 0 & (how < 0 | how > 0FFFFFFFFh)
        mov rdi, how
    else
        mov edi, how
    end if
    if set eq rsi
    else if set eq | set eq 0
        xors esi
    else if set in <rregs>
        mov rsi, set
    else
        mov esi, set
    end if
    if oset eq rdx
    else if oset eq | oset eq 0
        xors edx
    else if oset in <rregs>
        mov rdx, oset
    else
        mov edx, oset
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
    pp 14, rax
    syscall
}
