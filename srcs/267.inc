macro readlinkat dfd, path, buf, bufsiz {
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
    if buf eq rdx
    else if buf eq | buf eq 0
        xors edx
    else if buf in <rregs>
        mov rdx, buf
    else if buf eqtype 0 & _k_edx = _ep & _v_edx = buf
    else if buf eqtype 0
        mov edx, buf
        _kv edx, buf
    else
        mov edx, buf
    end if
    if bufsiz eq r10
    else if bufsiz eq | bufsiz eq 0
        xors r10d
    else if bufsiz in <rregs>
        mov r10, bufsiz
    else if bufsiz eqtype 0 & _k_r10d = _ep & _v_r10d = bufsiz
    else if bufsiz eqtype 0 & bufsiz >= -128 & bufsiz <= 127
        pp bufsiz, r10
        _kv r10d, bufsiz
    else if bufsiz eqtype 0 & (bufsiz < 0 | bufsiz > 0FFFFFFFFh)
        mov r10, bufsiz
        _kv r10d, bufsiz
    else if bufsiz eqtype 0
        mov r10d, bufsiz
        _kv r10d, bufsiz
    else
        mov r10d, bufsiz
    end if
    mov eax, 267
    syscall
}
