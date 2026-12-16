macro tgkill tgid, tid, sig {
    if tgid eq rdi
    else if tgid eq | tgid eq 0
        xors edi
    else if tgid in <rregs>
        mov rdi, tgid
    else if tgid eqtype 0 & _k_edi = _ep & _v_edi = tgid
    else if tgid eqtype 0 & tgid >= -128 & tgid <= 127
        pp tgid, rdi
        _kv edi, tgid
    else if tgid eqtype 0 & (tgid < 0 | tgid > 0FFFFFFFFh)
        mov rdi, tgid
        _kv edi, tgid
    else if tgid eqtype 0
        mov edi, tgid
        _kv edi, tgid
    else
        mov edi, tgid
    end if
    if tid eq rsi
    else if tid eq | tid eq 0
        xors esi
    else if tid in <rregs>
        mov rsi, tid
    else if tid eqtype 0 & _k_esi = _ep & _v_esi = tid
    else if tid eqtype 0 & tid >= -128 & tid <= 127
        pp tid, rsi
        _kv esi, tid
    else if tid eqtype 0 & (tid < 0 | tid > 0FFFFFFFFh)
        mov rsi, tid
        _kv esi, tid
    else if tid eqtype 0
        mov esi, tid
        _kv esi, tid
    else
        mov esi, tid
    end if
    if sig eq rdx
    else if sig eq | sig eq 0
        xors edx
    else if sig in <rregs>
        mov rdx, sig
    else if sig eqtype 0 & _k_edx = _ep & _v_edx = sig
    else if sig eqtype 0 & sig >= -128 & sig <= 127
        pp sig, rdx
        _kv edx, sig
    else if sig eqtype 0 & (sig < 0 | sig > 0FFFFFFFFh)
        mov rdx, sig
        _kv edx, sig
    else if sig eqtype 0
        mov edx, sig
        _kv edx, sig
    else
        mov edx, sig
    end if
    xors eax
    mov al, 234
    syscall
}
