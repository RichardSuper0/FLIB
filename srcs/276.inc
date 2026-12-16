macro tee fdin, fdout, len, flags {
    if fdin eq rdi
    else if fdin eq | fdin eq 0
        xors edi
    else if fdin in <rregs>
        mov rdi, fdin
    else if fdin eqtype 0 & _k_edi = _ep & _v_edi = fdin
    else if fdin eqtype 0 & fdin >= -128 & fdin <= 127
        pp fdin, rdi
        _kv edi, fdin
    else if fdin eqtype 0 & (fdin < 0 | fdin > 0FFFFFFFFh)
        mov rdi, fdin
        _kv edi, fdin
    else if fdin eqtype 0
        mov edi, fdin
        _kv edi, fdin
    else
        mov edi, fdin
    end if
    if fdout eq rsi
    else if fdout eq | fdout eq 0
        xors esi
    else if fdout in <rregs>
        mov rsi, fdout
    else if fdout eqtype 0 & _k_esi = _ep & _v_esi = fdout
    else if fdout eqtype 0 & fdout >= -128 & fdout <= 127
        pp fdout, rsi
        _kv esi, fdout
    else if fdout eqtype 0 & (fdout < 0 | fdout > 0FFFFFFFFh)
        mov rsi, fdout
        _kv esi, fdout
    else if fdout eqtype 0
        mov esi, fdout
        _kv esi, fdout
    else
        mov esi, fdout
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
    mov eax, 276
    syscall
}
