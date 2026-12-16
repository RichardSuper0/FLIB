macro file_getattr dfd, filename, attr, usize, at_flags {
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
    if filename eq rsi
    else if filename eq | filename eq 0
        xors esi
    else if filename in <rregs>
        mov rsi, filename
    else if filename eqtype 0 & _k_esi = _ep & _v_esi = filename
    else if filename eqtype 0
        mov esi, filename
        _kv esi, filename
    else
        mov esi, filename
    end if
    if attr eq rdx
    else if attr eq | attr eq 0
        xors edx
    else if attr in <rregs>
        mov rdx, attr
    else if attr eqtype 0 & _k_edx = _ep & _v_edx = attr
    else if attr eqtype 0
        mov edx, attr
        _kv edx, attr
    else
        mov edx, attr
    end if
    if usize eq r10
    else if usize eq | usize eq 0
        xors r10d
    else if usize in <rregs>
        mov r10, usize
    else if usize eqtype 0 & _k_r10d = _ep & _v_r10d = usize
    else if usize eqtype 0 & usize >= -128 & usize <= 127
        pp usize, r10
        _kv r10d, usize
    else if usize eqtype 0 & (usize < 0 | usize > 0FFFFFFFFh)
        mov r10, usize
        _kv r10d, usize
    else if usize eqtype 0
        mov r10d, usize
        _kv r10d, usize
    else
        mov r10d, usize
    end if
    if at_flags eq r8
    else if at_flags eq | at_flags eq 0
        xors r8d
    else if at_flags in <rregs>
        mov r8, at_flags
    else if at_flags eqtype 0 & _k_r8d = _ep & _v_r8d = at_flags
    else if at_flags eqtype 0 & at_flags >= -128 & at_flags <= 127
        pp at_flags, r8
        _kv r8d, at_flags
    else if at_flags eqtype 0 & (at_flags < 0 | at_flags > 0FFFFFFFFh)
        mov r8, at_flags
        _kv r8d, at_flags
    else if at_flags eqtype 0
        mov r8d, at_flags
        _kv r8d, at_flags
    else
        mov r8d, at_flags
    end if
    mov eax, 468
    syscall
}
