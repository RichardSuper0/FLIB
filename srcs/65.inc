macro semop semid, sops, nsops {
    if semid eq rdi
    else if semid eq | semid eq 0
        xors edi
    else if semid in <rregs>
        mov rdi, semid
    else if semid eqtype 0 & _k_edi = _ep & _v_edi = semid
    else if semid eqtype 0 & semid >= -128 & semid <= 127
        pp semid, rdi
        _kv edi, semid
    else if semid eqtype 0 & (semid < 0 | semid > 0FFFFFFFFh)
        mov rdi, semid
        _kv edi, semid
    else if semid eqtype 0
        mov edi, semid
        _kv edi, semid
    else
        mov edi, semid
    end if
    if sops eq rsi
    else if sops eq | sops eq 0
        xors esi
    else if sops in <rregs>
        mov rsi, sops
    else if sops eqtype 0 & _k_esi = _ep & _v_esi = sops
    else if sops eqtype 0
        mov esi, sops
        _kv esi, sops
    else
        mov esi, sops
    end if
    if nsops eq rdx
    else if nsops eq | nsops eq 0
        xors edx
    else if nsops in <rregs>
        mov rdx, nsops
    else if nsops eqtype 0 & _k_edx = _ep & _v_edx = nsops
    else if nsops eqtype 0 & nsops >= -128 & nsops <= 127
        pp nsops, rdx
        _kv edx, nsops
    else if nsops eqtype 0 & (nsops < 0 | nsops > 0FFFFFFFFh)
        mov rdx, nsops
        _kv edx, nsops
    else if nsops eqtype 0
        mov edx, nsops
        _kv edx, nsops
    else
        mov edx, nsops
    end if
    pp 65, rax
    syscall
}
