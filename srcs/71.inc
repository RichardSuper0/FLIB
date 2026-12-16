macro msgctl msqid, cmd, buf {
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
    if cmd eq rsi
    else if cmd eq | cmd eq 0
        xors esi
    else if cmd in <rregs>
        mov rsi, cmd
    else if cmd eqtype 0 & _k_esi = _ep & _v_esi = cmd
    else if cmd eqtype 0 & cmd >= -128 & cmd <= 127
        pp cmd, rsi
        _kv esi, cmd
    else if cmd eqtype 0 & (cmd < 0 | cmd > 0FFFFFFFFh)
        mov rsi, cmd
        _kv esi, cmd
    else if cmd eqtype 0
        mov esi, cmd
        _kv esi, cmd
    else
        mov esi, cmd
    end if
    if buf eq rdx
    else if buf eq | buf eq 0
        xors edx
    else if buf in <rregs>
        mov rdx, buf
    else if buf eqtype 0 & _k_edx = _ep & _v_edx = buf
    else if buf eqtype 0
        mov edx, buf
        _kv edx, buf
    else
        mov edx, buf
    end if
    pp 71, rax
    syscall
}
