macro pwrite64 fd, buf, count, offset {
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
    if buf eq rsi
    else if buf eq | buf eq 0
        xors esi
    else if buf in <rregs>
        mov rsi, buf
    else if buf eqtype 0 & _k_esi = _ep & _v_esi = buf
    else if buf eqtype 0
        mov esi, buf
        _kv esi, buf
    else
        mov esi, buf
    end if
    if count eq rdx
    else if count eq | count eq 0
        xors edx
    else if count in <rregs>
        mov rdx, count
    else if count eqtype 0 & _k_edx = _ep & _v_edx = count
    else if count eqtype 0 & count >= -128 & count <= 127
        pp count, rdx
        _kv edx, count
    else if count eqtype 0 & (count < 0 | count > 0FFFFFFFFh)
        mov rdx, count
        _kv edx, count
    else if count eqtype 0
        mov edx, count
        _kv edx, count
    else
        mov edx, count
    end if
    if offset eq r10
    else if offset eq | offset eq 0
        xors r10d
    else if offset in <rregs>
        mov r10, offset
    else if offset eqtype 0 & _k_r10d = _ep & _v_r10d = offset
    else if offset eqtype 0 & offset >= -128 & offset <= 127
        pp offset, r10
        _kv r10d, offset
    else if offset eqtype 0 & (offset < 0 | offset > 0FFFFFFFFh)
        mov r10, offset
        _kv r10d, offset
    else if offset eqtype 0
        mov r10d, offset
        _kv r10d, offset
    else
        mov r10d, offset
    end if
    pp 18, rax
    syscall
}
