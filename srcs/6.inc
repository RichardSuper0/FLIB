macro lstat file, buf {
    if file eq rdi
    else if file eq | file eq 0
        xors edi
    else if file in <rregs>
        mov rdi, file
    else if file eqtype 0 & _k_edi = _ep & _v_edi = file
    else if file eqtype 0
        mov edi, file
        _kv edi, file
    else
        mov edi, file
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
    pp 6, rax
    syscall
}
