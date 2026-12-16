macro fsetxattr fd, name, value, size, flags {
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
    if name eq rsi
    else if name eq | name eq 0
        xors esi
    else if name in <rregs>
        mov rsi, name
    else if name eqtype 0 & _k_esi = _ep & _v_esi = name
    else if name eqtype 0
        mov esi, name
        _kv esi, name
    else
        mov esi, name
    end if
    if value eq rdx
    else if value eq | value eq 0
        xors edx
    else if value in <rregs>
        mov rdx, value
    else if value eqtype 0 & _k_edx = _ep & _v_edx = value
    else if value eqtype 0
        mov edx, value
        _kv edx, value
    else
        mov edx, value
    end if
    if size eq r10
    else if size eq | size eq 0
        xors r10d
    else if size in <rregs>
        mov r10, size
    else if size eqtype 0 & _k_r10d = _ep & _v_r10d = size
    else if size eqtype 0 & size >= -128 & size <= 127
        pp size, r10
        _kv r10d, size
    else if size eqtype 0 & (size < 0 | size > 0FFFFFFFFh)
        mov r10, size
        _kv r10d, size
    else if size eqtype 0
        mov r10d, size
        _kv r10d, size
    else
        mov r10d, size
    end if
    if flags eq r8
    else if flags eq | flags eq 0
        xors r8d
    else if flags in <rregs>
        mov r8, flags
    else if flags eqtype 0 & _k_r8d = _ep & _v_r8d = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r8
        _kv r8d, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r8, flags
        _kv r8d, flags
    else if flags eqtype 0
        mov r8d, flags
        _kv r8d, flags
    else
        mov r8d, flags
    end if
    xors eax
    mov al, 190
    syscall
}
