macro lseek fd, offset, whence {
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
    if whence eq rdx
    else if whence eq | whence eq 0
        xors edx
    else if whence in <rregs>
        mov rdx, whence
    else if whence eqtype 0 & _k_edx = _ep & _v_edx = whence
    else if whence eqtype 0 & whence >= -128 & whence <= 127
        pp whence, rdx
        _kv edx, whence
    else if whence eqtype 0 & (whence < 0 | whence > 0FFFFFFFFh)
        mov rdx, whence
        _kv edx, whence
    else if whence eqtype 0
        mov edx, whence
        _kv edx, whence
    else
        mov edx, whence
    end if
    pp 8, rax
    syscall
}
