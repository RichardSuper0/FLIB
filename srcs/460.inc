macro lsm_set_self_attr attr, ctx, size, flags {
    if attr eq rdi
    else if attr eq | attr eq 0
        xors edi
    else if attr in <rregs>
        mov rdi, attr
    else if attr eqtype 0 & _k_edi = _ep & _v_edi = attr
    else if attr eqtype 0 & attr >= -128 & attr <= 127
        pp attr, rdi
        _kv edi, attr
    else if attr eqtype 0 & (attr < 0 | attr > 0FFFFFFFFh)
        mov rdi, attr
        _kv edi, attr
    else if attr eqtype 0
        mov edi, attr
        _kv edi, attr
    else
        mov edi, attr
    end if
    if ctx eq rsi
    else if ctx eq | ctx eq 0
        xors esi
    else if ctx in <rregs>
        mov rsi, ctx
    else if ctx eqtype 0 & _k_esi = _ep & _v_esi = ctx
    else if ctx eqtype 0
        mov esi, ctx
        _kv esi, ctx
    else
        mov esi, ctx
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
    if flags eq r10
    else if flags eq | flags eq 0
        xors r10d
    else if flags in <rregs>
        mov r10, flags
    else if flags eqtype 0 & _k_r10d = _ep & _v_r10d = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r10
        _kv r10d, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r10, flags
        _kv r10d, flags
    else if flags eqtype 0
        mov r10d, flags
        _kv r10d, flags
    else
        mov r10d, flags
    end if
    mov eax, 460
    syscall
}
