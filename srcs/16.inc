macro ioctl fd, cmd, arg {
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
    if arg eq rdx
    else if arg eq | arg eq 0
        xors edx
    else if arg in <rregs>
        mov rdx, arg
    else if arg eqtype 0 & _k_edx = _ep & _v_edx = arg
    else if arg eqtype 0 & arg >= -128 & arg <= 127
        pp arg, rdx
        _kv edx, arg
    else if arg eqtype 0 & (arg < 0 | arg > 0FFFFFFFFh)
        mov rdx, arg
        _kv edx, arg
    else if arg eqtype 0
        mov edx, arg
        _kv edx, arg
    else
        mov edx, arg
    end if
    pp 16, rax
    syscall
}
