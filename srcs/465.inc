macro listxattrat dfd, path, at_flags, lst, size {
    if dfd eq rdi
    else if dfd eq | dfd eq 0
        xors edi
    else if dfd in <rregs>
        mov rdi, dfd
    else if dfd eqtype 0 & _k_edi = _ep & _v_edi = dfd
    else if dfd eqtype 0 & dfd >= -128 & dfd <= 127
        pp dfd, rdi
        _kv edi, dfd
    else if dfd eqtype 0 & (dfd < 0 | dfd > 0FFFFFFFFh)
        mov rdi, dfd
        _kv edi, dfd
    else if dfd eqtype 0
        mov edi, dfd
        _kv edi, dfd
    else
        mov edi, dfd
    end if
    if path eq rsi
    else if path eq | path eq 0
        xors esi
    else if path in <rregs>
        mov rsi, path
    else if path eqtype 0 & _k_esi = _ep & _v_esi = path
    else if path eqtype 0
        mov esi, path
        _kv esi, path
    else
        mov esi, path
    end if
    if at_flags eq rdx
    else if at_flags eq | at_flags eq 0
        xors edx
    else if at_flags in <rregs>
        mov rdx, at_flags
    else if at_flags eqtype 0 & _k_edx = _ep & _v_edx = at_flags
    else if at_flags eqtype 0 & at_flags >= -128 & at_flags <= 127
        pp at_flags, rdx
        _kv edx, at_flags
    else if at_flags eqtype 0 & (at_flags < 0 | at_flags > 0FFFFFFFFh)
        mov rdx, at_flags
        _kv edx, at_flags
    else if at_flags eqtype 0
        mov edx, at_flags
        _kv edx, at_flags
    else
        mov edx, at_flags
    end if
    if lst eq r10
    else if lst eq | lst eq 0
        xors r10d
    else if lst in <rregs>
        mov r10, lst
    else if lst eqtype 0 & _k_r10d = _ep & _v_r10d = lst
    else if lst eqtype 0
        mov r10d, lst
        _kv r10d, lst
    else
        mov r10d, lst
    end if
    if size eq r8
    else if size eq | size eq 0
        xors r8d
    else if size in <rregs>
        mov r8, size
    else if size eqtype 0 & _k_r8d = _ep & _v_r8d = size
    else if size eqtype 0 & size >= -128 & size <= 127
        pp size, r8
        _kv r8d, size
    else if size eqtype 0 & (size < 0 | size > 0FFFFFFFFh)
        mov r8, size
        _kv r8d, size
    else if size eqtype 0
        mov r8d, size
        _kv r8d, size
    else
        mov r8d, size
    end if
    mov eax, 465
    syscall
}
