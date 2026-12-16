macro quotactl_fd fd, cmd, id, addr {
    if fd eq rdi
    else if fd eq | fd eq 0
        xors edi
    else if fd in <rregs>
        mov rdi, fd
    else if fd eqtype 0 & _k_edi = _ep & _v_edi = fd
    else if fd eqtype 0 & fd >= -128 & fd <= 127
        pp fd, rdi
        _kv edi, fd
    else if fd eqtype 0 & (fd < 0 | fd > 0FFFFFFFFh)
        mov rdi, fd
        _kv edi, fd
    else if fd eqtype 0
        mov edi, fd
        _kv edi, fd
    else
        mov edi, fd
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
    mov eax, 443
    syscall
}
