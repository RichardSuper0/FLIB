macro statfs path, buf {
    if path eq rdi
    else if path eq | path eq 0
        xors edi
    else if path in <rregs>
        mov rdi, path
    else if path eqtype 0 & _k_edi = _ep & _v_edi = path
    else if path eqtype 0
        mov edi, path
        _kv edi, path
    else
        mov edi, path
    end if
    if buf eq rsi
    else if buf eq | buf eq 0
        xors esi
    else if buf in <rregs>
        mov rsi, buf
    else if buf eqtype 0 & _k_esi = _ep & _v_esi = buf
    else if buf eqtype 0
        mov esi, buf
        _kv esi, buf
    else
        mov esi, buf
    end if
    xors eax
    mov al, 137
    syscall
}
