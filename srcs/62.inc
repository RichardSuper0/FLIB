macro kill pid, sig {
    if pid eq rdi
    else if pid eq | pid eq 0
        xors edi
    else if pid in <rregs>
        mov rdi, pid
    else if pid eqtype 0 & pid >= -128 & pid <= 127
        pp pid, rdi
    else if pid eqtype 0 & (pid < 0 | pid > 0FFFFFFFFh)
        mov rdi, pid
    else
        mov edi, pid
    end if
    if sig eq rsi
    else if sig eq | sig eq 0
        xors esi
    else if sig in <rregs>
        mov rsi, sig
    else if sig eqtype 0 & sig >= -128 & sig <= 127
        pp sig, rsi
    else if sig eqtype 0 & (sig < 0 | sig > 0FFFFFFFFh)
        mov rsi, sig
    else
        mov esi, sig
    end if
    pp 62, rax
    syscall
}
