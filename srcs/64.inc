macro semget key, nsems, semflg {
    if key eq rdi
    else if key eq | key eq 0
        xors edi
    else if key in <rregs>
        mov rdi, key
    else if key eqtype 0 & _k_edi = _ep & _v_edi = key
    else if key eqtype 0 & key >= -128 & key <= 127
        pp key, rdi
        _kv edi, key
    else if key eqtype 0 & (key < 0 | key > 0FFFFFFFFh)
        mov rdi, key
        _kv edi, key
    else if key eqtype 0
        mov edi, key
        _kv edi, key
    else
        mov edi, key
    end if
    if nsems eq rsi
    else if nsems eq | nsems eq 0
        xors esi
    else if nsems in <rregs>
        mov rsi, nsems
    else if nsems eqtype 0 & _k_esi = _ep & _v_esi = nsems
    else if nsems eqtype 0 & nsems >= -128 & nsems <= 127
        pp nsems, rsi
        _kv esi, nsems
    else if nsems eqtype 0 & (nsems < 0 | nsems > 0FFFFFFFFh)
        mov rsi, nsems
        _kv esi, nsems
    else if nsems eqtype 0
        mov esi, nsems
        _kv esi, nsems
    else
        mov esi, nsems
    end if
    if semflg eq rdx
    else if semflg eq | semflg eq 0
        xors edx
    else if semflg in <rregs>
        mov rdx, semflg
    else if semflg eqtype 0 & _k_edx = _ep & _v_edx = semflg
    else if semflg eqtype 0 & semflg >= -128 & semflg <= 127
        pp semflg, rdx
        _kv edx, semflg
    else if semflg eqtype 0 & (semflg < 0 | semflg > 0FFFFFFFFh)
        mov rdx, semflg
        _kv edx, semflg
    else if semflg eqtype 0
        mov edx, semflg
        _kv edx, semflg
    else
        mov edx, semflg
    end if
    pp 64, rax
    syscall
}
