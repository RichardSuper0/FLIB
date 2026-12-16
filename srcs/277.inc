macro sync_file_range fd, offset, nbytes, flags {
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
    if offset eq rsi
    else if offset eq | offset eq 0
        xors esi
    else if offset in <rregs>
        mov rsi, offset
    else if offset eqtype 0 & _k_esi = _ep & _v_esi = offset
    else if offset eqtype 0 & offset >= -128 & offset <= 127
        pp offset, rsi
        _kv esi, offset
    else if offset eqtype 0 & (offset < 0 | offset > 0FFFFFFFFh)
        mov rsi, offset
        _kv esi, offset
    else if offset eqtype 0
        mov esi, offset
        _kv esi, offset
    else
        mov esi, offset
    end if
    if nbytes eq rdx
    else if nbytes eq | nbytes eq 0
        xors edx
    else if nbytes in <rregs>
        mov rdx, nbytes
    else if nbytes eqtype 0 & _k_edx = _ep & _v_edx = nbytes
    else if nbytes eqtype 0 & nbytes >= -128 & nbytes <= 127
        pp nbytes, rdx
        _kv edx, nbytes
    else if nbytes eqtype 0 & (nbytes < 0 | nbytes > 0FFFFFFFFh)
        mov rdx, nbytes
        _kv edx, nbytes
    else if nbytes eqtype 0
        mov edx, nbytes
        _kv edx, nbytes
    else
        mov edx, nbytes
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
    mov eax, 277
    syscall
}
