macro open_tree_attr dfd, path, flags, uattr, usize {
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
    if flags eq rdx
    else if flags eq | flags eq 0
        xors edx
    else if flags in <rregs>
        mov rdx, flags
    else if flags eqtype 0 & _k_edx = _ep & _v_edx = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rdx
        _kv edx, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rdx, flags
        _kv edx, flags
    else if flags eqtype 0
        mov edx, flags
        _kv edx, flags
    else
        mov edx, flags
    end if
    if uattr eq r10
    else if uattr eq | uattr eq 0
        xors r10d
    else if uattr in <rregs>
        mov r10, uattr
    else if uattr eqtype 0 & _k_r10d = _ep & _v_r10d = uattr
    else if uattr eqtype 0
        mov r10d, uattr
        _kv r10d, uattr
    else
        mov r10d, uattr
    end if
    if usize eq r8
    else if usize eq | usize eq 0
        xors r8d
    else if usize in <rregs>
        mov r8, usize
    else if usize eqtype 0 & _k_r8d = _ep & _v_r8d = usize
    else if usize eqtype 0 & usize >= -128 & usize <= 127
        pp usize, r8
        _kv r8d, usize
    else if usize eqtype 0 & (usize < 0 | usize > 0FFFFFFFFh)
        mov r8, usize
        _kv r8d, usize
    else if usize eqtype 0
        mov r8d, usize
        _kv r8d, usize
    else
        mov r8d, usize
    end if
    mov eax, 467
    syscall
}
