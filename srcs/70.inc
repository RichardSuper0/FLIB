macro msgrcv msqid, msgp, msgsz, msgtyp, msgflg {
    if msqid eq rdi
    else if msqid eq | msqid eq 0
        xors edi
    else if msqid in <rregs>
        mov rdi, msqid
    else if msqid eqtype 0 & _k_edi = _ep & _v_edi = msqid
    else if msqid eqtype 0 & msqid >= -128 & msqid <= 127
        pp msqid, rdi
        _kv edi, msqid
    else if msqid eqtype 0 & (msqid < 0 | msqid > 0FFFFFFFFh)
        mov rdi, msqid
        _kv edi, msqid
    else if msqid eqtype 0
        mov edi, msqid
        _kv edi, msqid
    else
        mov edi, msqid
    end if
    if msgp eq rsi
    else if msgp eq | msgp eq 0
        xors esi
    else if msgp in <rregs>
        mov rsi, msgp
    else if msgp eqtype 0 & _k_esi = _ep & _v_esi = msgp
    else if msgp eqtype 0
        mov esi, msgp
        _kv esi, msgp
    else
        mov esi, msgp
    end if
    if msgsz eq rdx
    else if msgsz eq | msgsz eq 0
        xors edx
    else if msgsz in <rregs>
        mov rdx, msgsz
    else if msgsz eqtype 0 & _k_edx = _ep & _v_edx = msgsz
    else if msgsz eqtype 0 & msgsz >= -128 & msgsz <= 127
        pp msgsz, rdx
        _kv edx, msgsz
    else if msgsz eqtype 0 & (msgsz < 0 | msgsz > 0FFFFFFFFh)
        mov rdx, msgsz
        _kv edx, msgsz
    else if msgsz eqtype 0
        mov edx, msgsz
        _kv edx, msgsz
    else
        mov edx, msgsz
    end if
    if msgtyp eq r10
    else if msgtyp eq | msgtyp eq 0
        xors r10d
    else if msgtyp in <rregs>
        mov r10, msgtyp
    else if msgtyp eqtype 0 & _k_r10d = _ep & _v_r10d = msgtyp
    else if msgtyp eqtype 0 & msgtyp >= -128 & msgtyp <= 127
        pp msgtyp, r10
        _kv r10d, msgtyp
    else if msgtyp eqtype 0 & (msgtyp < 0 | msgtyp > 0FFFFFFFFh)
        mov r10, msgtyp
        _kv r10d, msgtyp
    else if msgtyp eqtype 0
        mov r10d, msgtyp
        _kv r10d, msgtyp
    else
        mov r10d, msgtyp
    end if
    if msgflg eq r8
    else if msgflg eq | msgflg eq 0
        xors r8d
    else if msgflg in <rregs>
        mov r8, msgflg
    else if msgflg eqtype 0 & _k_r8d = _ep & _v_r8d = msgflg
    else if msgflg eqtype 0 & msgflg >= -128 & msgflg <= 127
        pp msgflg, r8
        _kv r8d, msgflg
    else if msgflg eqtype 0 & (msgflg < 0 | msgflg > 0FFFFFFFFh)
        mov r8, msgflg
        _kv r8d, msgflg
    else if msgflg eqtype 0
        mov r8d, msgflg
        _kv r8d, msgflg
    else
        mov r8d, msgflg
    end if
    pp 70, rax
    syscall
}
