macro pwritev2 fd, vec, vlen, pos_l, pos_h, flags {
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
    if vec eq rsi
    else if vec eq | vec eq 0
        xors esi
    else if vec in <rregs>
        mov rsi, vec
    else if vec eqtype 0 & _k_esi = _ep & _v_esi = vec
    else if vec eqtype 0
        mov esi, vec
        _kv esi, vec
    else
        mov esi, vec
    end if
    if vlen eq rdx
    else if vlen eq | vlen eq 0
        xors edx
    else if vlen in <rregs>
        mov rdx, vlen
    else if vlen eqtype 0 & _k_edx = _ep & _v_edx = vlen
    else if vlen eqtype 0 & vlen >= -128 & vlen <= 127
        pp vlen, rdx
        _kv edx, vlen
    else if vlen eqtype 0 & (vlen < 0 | vlen > 0FFFFFFFFh)
        mov rdx, vlen
        _kv edx, vlen
    else if vlen eqtype 0
        mov edx, vlen
        _kv edx, vlen
    else
        mov edx, vlen
    end if
    if pos_l eq r10
    else if pos_l eq | pos_l eq 0
        xors r10d
    else if pos_l in <rregs>
        mov r10, pos_l
    else if pos_l eqtype 0 & _k_r10d = _ep & _v_r10d = pos_l
    else if pos_l eqtype 0 & pos_l >= -128 & pos_l <= 127
        pp pos_l, r10
        _kv r10d, pos_l
    else if pos_l eqtype 0 & (pos_l < 0 | pos_l > 0FFFFFFFFh)
        mov r10, pos_l
        _kv r10d, pos_l
    else if pos_l eqtype 0
        mov r10d, pos_l
        _kv r10d, pos_l
    else
        mov r10d, pos_l
    end if
    if pos_h eq r8
    else if pos_h eq | pos_h eq 0
        xors r8d
    else if pos_h in <rregs>
        mov r8, pos_h
    else if pos_h eqtype 0 & _k_r8d = _ep & _v_r8d = pos_h
    else if pos_h eqtype 0 & pos_h >= -128 & pos_h <= 127
        pp pos_h, r8
        _kv r8d, pos_h
    else if pos_h eqtype 0 & (pos_h < 0 | pos_h > 0FFFFFFFFh)
        mov r8, pos_h
        _kv r8d, pos_h
    else if pos_h eqtype 0
        mov r8d, pos_h
        _kv r8d, pos_h
    else
        mov r8d, pos_h
    end if
    if flags eq r9
    else if flags eq | flags eq 0
        xors r9d
    else if flags in <rregs>
        mov r9, flags
    else if flags eqtype 0 & _k_r9d = _ep & _v_r9d = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r9
        _kv r9d, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r9, flags
        _kv r9d, flags
    else if flags eqtype 0
        mov r9d, flags
        _kv r9d, flags
    else
        mov r9d, flags
    end if
    mov eax, 328
    syscall
}
