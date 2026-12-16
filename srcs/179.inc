macro quotactl cmd, special, id, addr {
    if cmd eq rdi
    else if cmd eq | cmd eq 0
        xors edi
    else if cmd in <rregs>
        mov rdi, cmd
    else if cmd eqtype 0 & _k_edi = _ep & _v_edi = cmd
    else if cmd eqtype 0 & cmd >= -128 & cmd <= 127
        pp cmd, rdi
        _kv edi, cmd
    else if cmd eqtype 0 & (cmd < 0 | cmd > 0FFFFFFFFh)
        mov rdi, cmd
        _kv edi, cmd
    else if cmd eqtype 0
        mov edi, cmd
        _kv edi, cmd
    else
        mov edi, cmd
    end if
    if special eq rsi
    else if special eq | special eq 0
        xors esi
    else if special in <rregs>
        mov rsi, special
    else if special eqtype 0 & _k_esi = _ep & _v_esi = special
    else if special eqtype 0
        mov esi, special
        _kv esi, special
    else
        mov esi, special
    end if
    if id eq rdx
    else if id eq | id eq 0
        xors edx
    else if id in <rregs>
        mov rdx, id
    else if id eqtype 0 & _k_edx = _ep & _v_edx = id
    else if id eqtype 0 & id >= -128 & id <= 127
        pp id, rdx
        _kv edx, id
    else if id eqtype 0 & (id < 0 | id > 0FFFFFFFFh)
        mov rdx, id
        _kv edx, id
    else if id eqtype 0
        mov edx, id
        _kv edx, id
    else
        mov edx, id
    end if
    if addr eq r10
    else if addr eq | addr eq 0
        xors r10d
    else if addr in <rregs>
        mov r10, addr
    else if addr eqtype 0 & _k_r10d = _ep & _v_r10d = addr
    else if addr eqtype 0
        mov r10d, addr
        _kv r10d, addr
    else
        mov r10d, addr
    end if
    xors eax
    mov al, 179
    syscall
}
