macro exit_group code {
    if code eq rdi
    else if code eq | code eq 0
        xors edi
    else if code in <rregs>
        mov rdi, code
    else if code eqtype 0 & _k_edi = _ep & _v_edi = code
    else if code eqtype 0 & code >= -128 & code <= 127
        pp code, rdi
        _kv edi, code
    else if code eqtype 0 & (code < 0 | code > 0FFFFFFFFh)
        mov rdi, code
        _kv edi, code
    else if code eqtype 0
        mov edi, code
        _kv edi, code
    else
        mov edi, code
    end if
    xors eax
    mov al, 231
    syscall
}
