macro tkill tid, sig {
    if tid eq rdi
    else if tid eq | tid eq 0
        xors edi
    else if tid in <rregs>
        mov rdi, tid
    else if tid eqtype 0 & tid >= -128 & tid <= 127
        pp tid, rdi
    else if tid eqtype 0 & (tid < 0 | tid > 0FFFFFFFFh)
        mov rdi, tid
    else
        mov edi, tid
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
    mov eax, 200
    syscall
}
