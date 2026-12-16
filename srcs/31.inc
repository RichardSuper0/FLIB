macro shmctl shmid, cmd, buf {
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
    pp 31, rax
    syscall
}
