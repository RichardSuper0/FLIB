macro openat2 dfd, filename, how, size {
    if dfd eq rdi
    else if dfd eq | dfd eq 0
        xors edi
    else if dfd in <rregs>
        mov rdi, dfd
    else if dfd eqtype 0 & _k_edi = _ep & _v_edi = dfd
    else if dfd eqtype 0 & dfd >= -128 & dfd <= 127
        pp dfd, rdi
        _kv edi, dfd
    else if dfd eqtype 0 & (dfd < 0 | dfd > 0FFFFFFFFh)
        mov rdi, dfd
        _kv edi, dfd
    else if dfd eqtype 0
        mov edi, dfd
        _kv edi, dfd
    else
        mov edi, dfd
    end if
    if filename eq rsi
    else if filename eq | filename eq 0
        xors esi
    else if filename in <rregs>
        mov rsi, filename
    else if filename eqtype 0 & _k_esi = _ep & _v_esi = filename
    else if filename eqtype 0
        mov esi, filename
        _kv esi, filename
    else
        mov esi, filename
    end if
    if how eq rdx
    else if how eq | how eq 0
        xors edx
    else if how in <rregs>
        mov rdx, how
    else if how eqtype 0 & _k_edx = _ep & _v_edx = how
    else if how eqtype 0
        mov edx, how
        _kv edx, how
    else
        mov edx, how
    end if
    if size eq r10
    else if size eq | size eq 0
        xors r10d
    else if size in <rregs>
        mov r10, size
    else if size eqtype 0 & _k_r10d = _ep & _v_r10d = size
    else if size eqtype 0 & size >= -128 & size <= 127
        pp size, r10
        _kv r10d, size
    else if size eqtype 0 & (size < 0 | size > 0FFFFFFFFh)
        mov r10, size
        _kv r10d, size
    else if size eqtype 0
        mov r10d, size
        _kv r10d, size
    else
        mov r10d, size
    end if
    mov eax, 437
    syscall
}
