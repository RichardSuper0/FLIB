macro sendfile out_fd, in_fd, offset, count {
    if out_fd eq rdi
    else if out_fd eq | out_fd eq 0
        xors edi
    else if out_fd in <rregs>
        mov rdi, out_fd
    else if out_fd eqtype 0 & _k_edi = _ep & _v_edi = out_fd
    else if out_fd eqtype 0 & out_fd >= -128 & out_fd <= 127
        pp out_fd, rdi
        _kv edi, out_fd
    else if out_fd eqtype 0 & (out_fd < 0 | out_fd > 0FFFFFFFFh)
        mov rdi, out_fd
        _kv edi, out_fd
    else if out_fd eqtype 0
        mov edi, out_fd
        _kv edi, out_fd
    else
        mov edi, out_fd
    end if
    if in_fd eq rsi
    else if in_fd eq | in_fd eq 0
        xors esi
    else if in_fd in <rregs>
        mov rsi, in_fd
    else if in_fd eqtype 0 & _k_esi = _ep & _v_esi = in_fd
    else if in_fd eqtype 0 & in_fd >= -128 & in_fd <= 127
        pp in_fd, rsi
        _kv esi, in_fd
    else if in_fd eqtype 0 & (in_fd < 0 | in_fd > 0FFFFFFFFh)
        mov rsi, in_fd
        _kv esi, in_fd
    else if in_fd eqtype 0
        mov esi, in_fd
        _kv esi, in_fd
    else
        mov esi, in_fd
    end if
    if offset eq rdx
    else if offset eq | offset eq 0
        xors edx
    else if offset in <rregs>
        mov rdx, offset
    else if offset eqtype 0 & _k_edx = _ep & _v_edx = offset
    else if offset eqtype 0
        mov edx, offset
        _kv edx, offset
    else
        mov edx, offset
    end if
    if count eq r10
    else if count eq | count eq 0
        xors r10d
    else if count in <rregs>
        mov r10, count
    else if count eqtype 0 & _k_r10d = _ep & _v_r10d = count
    else if count eqtype 0 & count >= -128 & count <= 127
        pp count, r10
        _kv r10d, count
    else if count eqtype 0 & (count < 0 | count > 0FFFFFFFFh)
        mov r10, count
        _kv r10d, count
    else if count eqtype 0
        mov r10d, count
        _kv r10d, count
    else
        mov r10d, count
    end if
    pp 40, rax
    syscall
}
