macro ioctl fd, cmd, arg {
    if fd eq rdi
    else if fd eq | fd eq 0
        xors edi
    else if fd in <rregs>
        mov rdi, fd
    else if fd eqtype 0 & fd >= -128 & fd <= 127
        pp fd, rdi
    else if fd eqtype 0 & (fd < 0 | fd > 0FFFFFFFFh)
        mov rdi, fd
    else
        mov edi, fd
    end if
    if cmd eq rsi
    else if cmd eq | cmd eq 0
        xors esi
    else if cmd in <rregs>
        mov rsi, cmd
    else if cmd eqtype 0 & cmd >= -128 & cmd <= 127
        pp cmd, rsi
    else if cmd eqtype 0 & (cmd < 0 | cmd > 0FFFFFFFFh)
        mov rsi, cmd
    else
        mov esi, cmd
    end if
    if arg eq rdx
    else if arg eq | arg eq 0
        xors edx
    else if arg in <rregs>
        mov rdx, arg
    else if arg eqtype 0 & arg >= -128 & arg <= 127
        pp arg, rdx
    else if arg eqtype 0 & (arg < 0 | arg > 0FFFFFFFFh)
        mov rdx, arg
    else
        mov edx, arg
    end if
    pp 16, rax
    syscall
}
