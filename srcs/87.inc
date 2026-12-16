macro unlink path {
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
    pp 87, rax
    syscall
}
