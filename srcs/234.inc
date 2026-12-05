macro tgkill tgid, tid, sig {
    if tgid eq rdi
    else if tgid eq | tgid eq 0
        xors edi
    else if tgid in <rregs>
        mov rdi, tgid
    else if tgid eqtype 0 & tgid >= -128 & tgid <= 127
        pp tgid, rdi
    else if tgid eqtype 0 & (tgid < 0 | tgid > 0FFFFFFFFh)
        mov rdi, tgid
    else
        mov edi, tgid
    end if
    if tid eq rsi
    else if tid eq | tid eq 0
        xors esi
    else if tid in <rregs>
        mov rsi, tid
    else if tid eqtype 0 & tid >= -128 & tid <= 127
        pp tid, rsi
    else if tid eqtype 0 & (tid < 0 | tid > 0FFFFFFFFh)
        mov rsi, tid
    else
        mov esi, tid
    end if
    if sig eq rdx
    else if sig eq | sig eq 0
        xors edx
    else if sig in <rregs>
        mov rdx, sig
    else if sig eqtype 0 & sig >= -128 & sig <= 127
        pp sig, rdx
    else if sig eqtype 0 & (sig < 0 | sig > 0FFFFFFFFh)
        mov rdx, sig
    else
        mov edx, sig
    end if
    mov eax, 234
    syscall
}
