macro shmat shmid, shmaddr, shmflg {
    if shmid eq rdi
    else if shmid eq | shmid eq 0
        xors edi
    else if shmid in <rregs>
        mov rdi, shmid
    else if shmid eqtype 0 & _k_edi = _ep & _v_edi = shmid
    else if shmid eqtype 0 & shmid >= -128 & shmid <= 127
        pp shmid, rdi
        _kv edi, shmid
    else if shmid eqtype 0 & (shmid < 0 | shmid > 0FFFFFFFFh)
        mov rdi, shmid
        _kv edi, shmid
    else if shmid eqtype 0
        mov edi, shmid
        _kv edi, shmid
    else
        mov edi, shmid
    end if
    if shmaddr eq rsi
    else if shmaddr eq | shmaddr eq 0
        xors esi
    else if shmaddr in <rregs>
        mov rsi, shmaddr
    else if shmaddr eqtype 0 & _k_esi = _ep & _v_esi = shmaddr
    else if shmaddr eqtype 0
        mov esi, shmaddr
        _kv esi, shmaddr
    else
        mov esi, shmaddr
    end if
    if shmflg eq rdx
    else if shmflg eq | shmflg eq 0
        xors edx
    else if shmflg in <rregs>
        mov rdx, shmflg
    else if shmflg eqtype 0 & _k_edx = _ep & _v_edx = shmflg
    else if shmflg eqtype 0 & shmflg >= -128 & shmflg <= 127
        pp shmflg, rdx
        _kv edx, shmflg
    else if shmflg eqtype 0 & (shmflg < 0 | shmflg > 0FFFFFFFFh)
        mov rdx, shmflg
        _kv edx, shmflg
    else if shmflg eqtype 0
        mov edx, shmflg
        _kv edx, shmflg
    else
        mov edx, shmflg
    end if
    pp 30, rax
    syscall
}
