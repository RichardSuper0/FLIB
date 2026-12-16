macro mmap addr, length, prot, flags, fd, offset {
    if addr eq rdi
    else if addr eq | addr eq 0
        xors edi
    else if addr in <rregs>
        mov rdi, addr
    else if addr eqtype 0 & _k_edi = _ep & _v_edi = addr
    else if addr eqtype 0
        mov edi, addr
        _kv edi, addr
    else
        mov edi, addr
    end if
    if length eq rsi
    else if length eq | length eq 0
        xors esi
    else if length in <rregs>
        mov rsi, length
    else if length eqtype 0 & _k_esi = _ep & _v_esi = length
    else if length eqtype 0 & length >= -128 & length <= 127
        pp length, rsi
        _kv esi, length
    else if length eqtype 0 & (length < 0 | length > 0FFFFFFFFh)
        mov rsi, length
        _kv esi, length
    else if length eqtype 0
        mov esi, length
        _kv esi, length
    else
        mov esi, length
    end if
    if prot eq rdx
    else if prot eq | prot eq 0
        xors edx
    else if prot in <rregs>
        mov rdx, prot
    else if prot eqtype 0 & _k_edx = _ep & _v_edx = prot
    else if prot eqtype 0 & prot >= -128 & prot <= 127
        pp prot, rdx
        _kv edx, prot
    else if prot eqtype 0 & (prot < 0 | prot > 0FFFFFFFFh)
        mov rdx, prot
        _kv edx, prot
    else if prot eqtype 0
        mov edx, prot
        _kv edx, prot
    else
        mov edx, prot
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
    if fd eq r8
    else if fd eq | fd eq 0
        xors r8d
    else if fd in <rregs>
        mov r8, fd
    else if fd eqtype 0 & _k_r8d = _ep & _v_r8d = fd
    else if fd eqtype 0 & fd >= -128 & fd <= 127
        pp fd, r8
        _kv r8d, fd
    else if fd eqtype 0 & (fd < 0 | fd > 0FFFFFFFFh)
        mov r8, fd
        _kv r8d, fd
    else if fd eqtype 0
        mov r8d, fd
        _kv r8d, fd
    else
        mov r8d, fd
    end if
    if offset eq r9
    else if offset eq | offset eq 0
        xors r9d
    else if offset in <rregs>
        mov r9, offset
    else if offset eqtype 0 & _k_r9d = _ep & _v_r9d = offset
    else if offset eqtype 0 & offset >= -128 & offset <= 127
        pp offset, r9
        _kv r9d, offset
    else if offset eqtype 0 & (offset < 0 | offset > 0FFFFFFFFh)
        mov r9, offset
        _kv r9d, offset
    else if offset eqtype 0
        mov r9d, offset
        _kv r9d, offset
    else
        mov r9d, offset
    end if
    pp 9, rax
    syscall
}
