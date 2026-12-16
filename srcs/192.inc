macro lgetxattr path, name, value, size {
    if path eq rdi
    else if path eq | path eq 0
        xors edi
    else if path in <rregs>
        mov rdi, path
    else if path eqtype 0 & _k_edi = _ep & _v_edi = path
    else if path eqtype 0
        mov edi, path
        _kv edi, path
    else
        mov edi, path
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
    xors eax
    mov al, 192
    syscall
}
