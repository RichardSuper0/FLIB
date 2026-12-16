macro rt_tgsigqueueinfo tgid, pid, sig, uinfo {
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
    if pid eq rsi
    else if pid eq | pid eq 0
        xors esi
    else if pid in <rregs>
        mov rsi, pid
    else if pid eqtype 0 & _k_esi = _ep & _v_esi = pid
    else if pid eqtype 0 & pid >= -128 & pid <= 127
        pp pid, rsi
        _kv esi, pid
    else if pid eqtype 0 & (pid < 0 | pid > 0FFFFFFFFh)
        mov rsi, pid
        _kv esi, pid
    else if pid eqtype 0
        mov esi, pid
        _kv esi, pid
    else
        mov esi, pid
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
    if uinfo eq r10
    else if uinfo eq | uinfo eq 0
        xors r10d
    else if uinfo in <rregs>
        mov r10, uinfo
    else if uinfo eqtype 0 & _k_r10d = _ep & _v_r10d = uinfo
    else if uinfo eqtype 0
        mov r10d, uinfo
        _kv r10d, uinfo
    else
        mov r10d, uinfo
    end if
    mov eax, 297
    syscall
}
