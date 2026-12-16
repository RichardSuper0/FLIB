macro tkill tid, sig {
    if tid eq rdi
    else if tid eq | tid eq 0
        xors edi
    else if tid in <rregs>
        mov rdi, tid
    else if tid eqtype 0 & _k_edi = _ep & _v_edi = tid
    else if tid eqtype 0 & tid >= -128 & tid <= 127
        pp tid, rdi
        _kv edi, tid
    else if tid eqtype 0 & (tid < 0 | tid > 0FFFFFFFFh)
        mov rdi, tid
        _kv edi, tid
    else if tid eqtype 0
        mov edi, tid
        _kv edi, tid
    else
        mov edi, tid
    end if
    if sig eq rsi
    else if sig eq | sig eq 0
        xors esi
    else if sig in <rregs>
        mov rsi, sig
    else if sig eqtype 0 & _k_esi = _ep & _v_esi = sig
    else if sig eqtype 0 & sig >= -128 & sig <= 127
        pp sig, rsi
        _kv esi, sig
    else if sig eqtype 0 & (sig < 0 | sig > 0FFFFFFFFh)
        mov rsi, sig
        _kv esi, sig
    else if sig eqtype 0
        mov esi, sig
        _kv esi, sig
    else
        mov esi, sig
    end if
    xors eax
    mov al, 200
    syscall
}
