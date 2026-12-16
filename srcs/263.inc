macro unlinkat dfd, path, flag {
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
    if path eq rsi
    else if path eq | path eq 0
        xors esi
    else if path in <rregs>
        mov rsi, path
    else if path eqtype 0 & _k_esi = _ep & _v_esi = path
    else if path eqtype 0
        mov esi, path
        _kv esi, path
    else
        mov esi, path
    end if
    if flag eq rdx
    else if flag eq | flag eq 0
        xors edx
    else if flag in <rregs>
        mov rdx, flag
    else if flag eqtype 0 & _k_edx = _ep & _v_edx = flag
    else if flag eqtype 0 & flag >= -128 & flag <= 127
        pp flag, rdx
        _kv edx, flag
    else if flag eqtype 0 & (flag < 0 | flag > 0FFFFFFFFh)
        mov rdx, flag
        _kv edx, flag
    else if flag eqtype 0
        mov edx, flag
        _kv edx, flag
    else
        mov edx, flag
    end if
    mov eax, 263
    syscall
}
