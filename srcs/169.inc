macro reboot magic1, magic2, cmd, arg {
    if magic1 eq rdi
    else if magic1 eq | magic1 eq 0
        xors edi
    else if magic1 in <rregs>
        mov rdi, magic1
    else if magic1 eqtype 0 & _k_edi = _ep & _v_edi = magic1
    else if magic1 eqtype 0 & magic1 >= -128 & magic1 <= 127
        pp magic1, rdi
        _kv edi, magic1
    else if magic1 eqtype 0 & (magic1 < 0 | magic1 > 0FFFFFFFFh)
        mov rdi, magic1
        _kv edi, magic1
    else if magic1 eqtype 0
        mov edi, magic1
        _kv edi, magic1
    else
        mov edi, magic1
    end if
    if magic2 eq rsi
    else if magic2 eq | magic2 eq 0
        xors esi
    else if magic2 in <rregs>
        mov rsi, magic2
    else if magic2 eqtype 0 & _k_esi = _ep & _v_esi = magic2
    else if magic2 eqtype 0 & magic2 >= -128 & magic2 <= 127
        pp magic2, rsi
        _kv esi, magic2
    else if magic2 eqtype 0 & (magic2 < 0 | magic2 > 0FFFFFFFFh)
        mov rsi, magic2
        _kv esi, magic2
    else if magic2 eqtype 0
        mov esi, magic2
        _kv esi, magic2
    else
        mov esi, magic2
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
    else if arg eqtype 0
        mov r10d, arg
        _kv r10d, arg
    else
        mov r10d, arg
    end if
    xors eax
    mov al, 169
    syscall
}
