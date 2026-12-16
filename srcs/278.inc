macro vmsplice fd, iov, nr_segs, flags {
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
    if iov eq rsi
    else if iov eq | iov eq 0
        xors esi
    else if iov in <rregs>
        mov rsi, iov
    else if iov eqtype 0 & _k_esi = _ep & _v_esi = iov
    else if iov eqtype 0
        mov esi, iov
        _kv esi, iov
    else
        mov esi, iov
    end if
    if nr_segs eq rdx
    else if nr_segs eq | nr_segs eq 0
        xors edx
    else if nr_segs in <rregs>
        mov rdx, nr_segs
    else if nr_segs eqtype 0 & _k_edx = _ep & _v_edx = nr_segs
    else if nr_segs eqtype 0 & nr_segs >= -128 & nr_segs <= 127
        pp nr_segs, rdx
        _kv edx, nr_segs
    else if nr_segs eqtype 0 & (nr_segs < 0 | nr_segs > 0FFFFFFFFh)
        mov rdx, nr_segs
        _kv edx, nr_segs
    else if nr_segs eqtype 0
        mov edx, nr_segs
        _kv edx, nr_segs
    else
        mov edx, nr_segs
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
    mov eax, 278
    syscall
}
