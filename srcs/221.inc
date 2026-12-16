macro fadvise64 fd, offset, len, advice {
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
    if len eq rdx
    else if len eq | len eq 0
        xors edx
    else if len in <rregs>
        mov rdx, len
    else if len eqtype 0 & _k_edx = _ep & _v_edx = len
    else if len eqtype 0 & len >= -128 & len <= 127
        pp len, rdx
        _kv edx, len
    else if len eqtype 0 & (len < 0 | len > 0FFFFFFFFh)
        mov rdx, len
        _kv edx, len
    else if len eqtype 0
        mov edx, len
        _kv edx, len
    else
        mov edx, len
    end if
    if advice eq r10
    else if advice eq | advice eq 0
        xors r10d
    else if advice in <rregs>
        mov r10, advice
    else if advice eqtype 0 & _k_r10d = _ep & _v_r10d = advice
    else if advice eqtype 0 & advice >= -128 & advice <= 127
        pp advice, r10
        _kv r10d, advice
    else if advice eqtype 0 & (advice < 0 | advice > 0FFFFFFFFh)
        mov r10, advice
        _kv r10d, advice
    else if advice eqtype 0
        mov r10d, advice
        _kv r10d, advice
    else
        mov r10d, advice
    end if
    xors eax
    mov al, 221
    syscall
}
