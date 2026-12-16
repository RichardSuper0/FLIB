macro setresuid ruid, euid, suid {
    if ruid eq rdi
    else if ruid eq | ruid eq 0
        xors edi
    else if ruid in <rregs>
        mov rdi, ruid
    else if ruid eqtype 0 & _k_edi = _ep & _v_edi = ruid
    else if ruid eqtype 0 & ruid >= -128 & ruid <= 127
        pp ruid, rdi
        _kv edi, ruid
    else if ruid eqtype 0 & (ruid < 0 | ruid > 0FFFFFFFFh)
        mov rdi, ruid
        _kv edi, ruid
    else if ruid eqtype 0
        mov edi, ruid
        _kv edi, ruid
    else
        mov edi, ruid
    end if
    if euid eq rsi
    else if euid eq | euid eq 0
        xors esi
    else if euid in <rregs>
        mov rsi, euid
    else if euid eqtype 0 & _k_esi = _ep & _v_esi = euid
    else if euid eqtype 0 & euid >= -128 & euid <= 127
        pp euid, rsi
        _kv esi, euid
    else if euid eqtype 0 & (euid < 0 | euid > 0FFFFFFFFh)
        mov rsi, euid
        _kv esi, euid
    else if euid eqtype 0
        mov esi, euid
        _kv esi, euid
    else
        mov esi, euid
    end if
    if suid eq rdx
    else if suid eq | suid eq 0
        xors edx
    else if suid in <rregs>
        mov rdx, suid
    else if suid eqtype 0 & _k_edx = _ep & _v_edx = suid
    else if suid eqtype 0 & suid >= -128 & suid <= 127
        pp suid, rdx
        _kv edx, suid
    else if suid eqtype 0 & (suid < 0 | suid > 0FFFFFFFFh)
        mov rdx, suid
        _kv edx, suid
    else if suid eqtype 0
        mov edx, suid
        _kv edx, suid
    else
        mov edx, suid
    end if
    pp 117, rax
    syscall
}
