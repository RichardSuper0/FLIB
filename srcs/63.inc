macro uname buf {
    if buf eq rdi
    else if buf eq | buf eq 0
        xors edi
    else if buf in <rregs>
        mov rdi, buf
    else if buf eqtype 0 & _k_edi = _ep & _v_edi = buf
    else if buf eqtype 0
        mov edi, buf
        _kv edi, buf
    else
        mov edi, buf
    end if
    pp 63, rax
    syscall
}
