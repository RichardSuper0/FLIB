macro pkey_mprotect start, len, prot, pkey {
    if start eq rdi
    else if start eq | start eq 0
        xors edi
    else if start in <rregs>
        mov rdi, start
    else if start eqtype 0 & _k_edi = _ep & _v_edi = start
    else if start eqtype 0 & start >= -128 & start <= 127
        pp start, rdi
        _kv edi, start
    else if start eqtype 0 & (start < 0 | start > 0FFFFFFFFh)
        mov rdi, start
        _kv edi, start
    else if start eqtype 0
        mov edi, start
        _kv edi, start
    else
        mov edi, start
    end if
    if len eq rsi
    else if len eq | len eq 0
        xors esi
    else if len in <rregs>
        mov rsi, len
    else if len eqtype 0 & _k_esi = _ep & _v_esi = len
    else if len eqtype 0 & len >= -128 & len <= 127
        pp len, rsi
        _kv esi, len
    else if len eqtype 0 & (len < 0 | len > 0FFFFFFFFh)
        mov rsi, len
        _kv esi, len
    else if len eqtype 0
        mov esi, len
        _kv esi, len
    else
        mov esi, len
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
    if pkey eq r10
    else if pkey eq | pkey eq 0
        xors r10d
    else if pkey in <rregs>
        mov r10, pkey
    else if pkey eqtype 0 & _k_r10d = _ep & _v_r10d = pkey
    else if pkey eqtype 0 & pkey >= -128 & pkey <= 127
        pp pkey, r10
        _kv r10d, pkey
    else if pkey eqtype 0 & (pkey < 0 | pkey > 0FFFFFFFFh)
        mov r10, pkey
        _kv r10d, pkey
    else if pkey eqtype 0
        mov r10d, pkey
        _kv r10d, pkey
    else
        mov r10d, pkey
    end if
    mov eax, 329
    syscall
}
