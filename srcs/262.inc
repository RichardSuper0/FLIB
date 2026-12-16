macro newfstatat dfd, file, buf, flag {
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
    if file eq rsi
    else if file eq | file eq 0
        xors esi
    else if file in <rregs>
        mov rsi, file
    else if file eqtype 0 & _k_esi = _ep & _v_esi = file
    else if file eqtype 0
        mov esi, file
        _kv esi, file
    else
        mov esi, file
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
    if flag eq r10
    else if flag eq | flag eq 0
        xors r10d
    else if flag in <rregs>
        mov r10, flag
    else if flag eqtype 0 & _k_r10d = _ep & _v_r10d = flag
    else if flag eqtype 0 & flag >= -128 & flag <= 127
        pp flag, r10
        _kv r10d, flag
    else if flag eqtype 0 & (flag < 0 | flag > 0FFFFFFFFh)
        mov r10, flag
        _kv r10d, flag
    else if flag eqtype 0
        mov r10d, flag
        _kv r10d, flag
    else
        mov r10d, flag
    end if
    mov eax, 262
    syscall
}
