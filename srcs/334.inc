macro rseq rs, rseq_len, flags, sig {
    if rs eq rdi
    else if rs eq | rs eq 0
        xors edi
    else if rs in <rregs>
        mov rdi, rs
    else if rs eqtype 0 & _k_edi = _ep & _v_edi = rs
    else if rs eqtype 0
        mov edi, rs
        _kv edi, rs
    else
        mov edi, rs
    end if
    if rseq_len eq rsi
    else if rseq_len eq | rseq_len eq 0
        xors esi
    else if rseq_len in <rregs>
        mov rsi, rseq_len
    else if rseq_len eqtype 0 & _k_esi = _ep & _v_esi = rseq_len
    else if rseq_len eqtype 0 & rseq_len >= -128 & rseq_len <= 127
        pp rseq_len, rsi
        _kv esi, rseq_len
    else if rseq_len eqtype 0 & (rseq_len < 0 | rseq_len > 0FFFFFFFFh)
        mov rsi, rseq_len
        _kv esi, rseq_len
    else if rseq_len eqtype 0
        mov esi, rseq_len
        _kv esi, rseq_len
    else
        mov esi, rseq_len
    end if
    if flags eq rdx
    else if flags eq | flags eq 0
        xors edx
    else if flags in <rregs>
        mov rdx, flags
    else if flags eqtype 0 & _k_edx = _ep & _v_edx = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rdx
        _kv edx, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rdx, flags
        _kv edx, flags
    else if flags eqtype 0
        mov edx, flags
        _kv edx, flags
    else
        mov edx, flags
    end if
    if sig eq r10
    else if sig eq | sig eq 0
        xors r10d
    else if sig in <rregs>
        mov r10, sig
    else if sig eqtype 0 & _k_r10d = _ep & _v_r10d = sig
    else if sig eqtype 0 & sig >= -128 & sig <= 127
        pp sig, r10
        _kv r10d, sig
    else if sig eqtype 0 & (sig < 0 | sig > 0FFFFFFFFh)
        mov r10, sig
        _kv r10d, sig
    else if sig eqtype 0
        mov r10d, sig
        _kv r10d, sig
    else
        mov r10d, sig
    end if
    mov eax, 334
    syscall
}
