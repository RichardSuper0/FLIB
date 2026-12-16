macro pkey_free pkey {
    if pkey eq rdi
    else if pkey eq | pkey eq 0
        xors edi
    else if pkey in <rregs>
        mov rdi, pkey
    else if pkey eqtype 0 & _k_edi = _ep & _v_edi = pkey
    else if pkey eqtype 0 & pkey >= -128 & pkey <= 127
        pp pkey, rdi
        _kv edi, pkey
    else if pkey eqtype 0 & (pkey < 0 | pkey > 0FFFFFFFFh)
        mov rdi, pkey
        _kv edi, pkey
    else if pkey eqtype 0
        mov edi, pkey
        _kv edi, pkey
    else
        mov edi, pkey
    end if
    mov eax, 331
    syscall
}
