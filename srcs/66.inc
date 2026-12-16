macro semctl semid, semnum, cmd, arg {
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
    if semnum eq rsi
    else if semnum eq | semnum eq 0
        xors esi
    else if semnum in <rregs>
        mov rsi, semnum
    else if semnum eqtype 0 & _k_esi = _ep & _v_esi = semnum
    else if semnum eqtype 0 & semnum >= -128 & semnum <= 127
        pp semnum, rsi
        _kv esi, semnum
    else if semnum eqtype 0 & (semnum < 0 | semnum > 0FFFFFFFFh)
        mov rsi, semnum
        _kv esi, semnum
    else if semnum eqtype 0
        mov esi, semnum
        _kv esi, semnum
    else
        mov esi, semnum
    end if
    if cmd eq rdx
    else if cmd eq | cmd eq 0
        xors edx
    else if cmd in <rregs>
        mov rdx, cmd
    else if cmd eqtype 0 & _k_edx = _ep & _v_edx = cmd
    else if cmd eqtype 0 & cmd >= -128 & cmd <= 127
        pp cmd, rdx
        _kv edx, cmd
    else if cmd eqtype 0 & (cmd < 0 | cmd > 0FFFFFFFFh)
        mov rdx, cmd
        _kv edx, cmd
    else if cmd eqtype 0
        mov edx, cmd
        _kv edx, cmd
    else
        mov edx, cmd
    end if
    if arg eq r10
    else if arg eq | arg eq 0
        xors r10d
    else if arg in <rregs>
        mov r10, arg
    else if arg eqtype 0 & _k_r10d = _ep & _v_r10d = arg
    else if arg eqtype 0 & arg >= -128 & arg <= 127
        pp arg, r10
        _kv r10d, arg
    else if arg eqtype 0 & (arg < 0 | arg > 0FFFFFFFFh)
        mov r10, arg
        _kv r10d, arg
    else if arg eqtype 0
        mov r10d, arg
        _kv r10d, arg
    else
        mov r10d, arg
    end if
    pp 66, rax
    syscall
}
