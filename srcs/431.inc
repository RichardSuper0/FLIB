macro fsconfig fs_fd, cmd, key, value, aux {
    if fs_fd eq rdi
    else if fs_fd eq | fs_fd eq 0
        xors edi
    else if fs_fd in <rregs>
        mov rdi, fs_fd
    else if fs_fd eqtype 0 & _k_edi = _ep & _v_edi = fs_fd
    else if fs_fd eqtype 0 & fs_fd >= -128 & fs_fd <= 127
        pp fs_fd, rdi
        _kv edi, fs_fd
    else if fs_fd eqtype 0 & (fs_fd < 0 | fs_fd > 0FFFFFFFFh)
        mov rdi, fs_fd
        _kv edi, fs_fd
    else if fs_fd eqtype 0
        mov edi, fs_fd
        _kv edi, fs_fd
    else
        mov edi, fs_fd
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
    if key eq rdx
    else if key eq | key eq 0
        xors edx
    else if key in <rregs>
        mov rdx, key
    else if key eqtype 0 & _k_edx = _ep & _v_edx = key
    else if key eqtype 0
        mov edx, key
        _kv edx, key
    else
        mov edx, key
    end if
    if value eq r10
    else if value eq | value eq 0
        xors r10d
    else if value in <rregs>
        mov r10, value
    else if value eqtype 0 & _k_r10d = _ep & _v_r10d = value
    else if value eqtype 0
        mov r10d, value
        _kv r10d, value
    else
        mov r10d, value
    end if
    if aux eq r8
    else if aux eq | aux eq 0
        xors r8d
    else if aux in <rregs>
        mov r8, aux
    else if aux eqtype 0 & _k_r8d = _ep & _v_r8d = aux
    else if aux eqtype 0 & aux >= -128 & aux <= 127
        pp aux, r8
        _kv r8d, aux
    else if aux eqtype 0 & (aux < 0 | aux > 0FFFFFFFFh)
        mov r8, aux
        _kv r8d, aux
    else if aux eqtype 0
        mov r8d, aux
        _kv r8d, aux
    else
        mov r8d, aux
    end if
    mov eax, 431
    syscall
}
