macro bpf cmd, attr, size, attr_common, size_common {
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
    if attr eq rsi
    else if attr eq | attr eq 0
        xors esi
    else if attr in <rregs>
        mov rsi, attr
    else if attr eqtype 0 & _k_esi = _ep & _v_esi = attr
    else if attr eqtype 0
        mov esi, attr
        _kv esi, attr
    else
        mov esi, attr
    end if
    if size eq rdx
    else if size eq | size eq 0
        xors edx
    else if size in <rregs>
        mov rdx, size
    else if size eqtype 0 & _k_edx = _ep & _v_edx = size
    else if size eqtype 0 & size >= -128 & size <= 127
        pp size, rdx
        _kv edx, size
    else if size eqtype 0 & (size < 0 | size > 0FFFFFFFFh)
        mov rdx, size
        _kv edx, size
    else if size eqtype 0
        mov edx, size
        _kv edx, size
    else
        mov edx, size
    end if
    if attr_common eq r10
    else if attr_common eq | attr_common eq 0
        xors r10d
    else if attr_common in <rregs>
        mov r10, attr_common
    else if attr_common eqtype 0 & _k_r10d = _ep & _v_r10d = attr_common
    else if attr_common eqtype 0
        mov r10d, attr_common
        _kv r10d, attr_common
    else
        mov r10d, attr_common
    end if
    if size_common eq r8
    else if size_common eq | size_common eq 0
        xors r8d
    else if size_common in <rregs>
        mov r8, size_common
    else if size_common eqtype 0 & _k_r8d = _ep & _v_r8d = size_common
    else if size_common eqtype 0 & size_common >= -128 & size_common <= 127
        pp size_common, r8
        _kv r8d, size_common
    else if size_common eqtype 0 & (size_common < 0 | size_common > 0FFFFFFFFh)
        mov r8, size_common
        _kv r8d, size_common
    else if size_common eqtype 0
        mov r8d, size_common
        _kv r8d, size_common
    else
        mov r8d, size_common
    end if
    mov eax, 321
    syscall
}
