macro pipe fds {
    if fds eq rdi
    else if fds eq | fds eq 0
        xors edi
    else if fds in <rregs>
        mov rdi, fds
    else if fds eqtype 0 & _k_edi = _ep & _v_edi = fds
    else if fds eqtype 0
        mov edi, fds
        _kv edi, fds
    else
        mov edi, fds
    end if
    pp 22, rax
    syscall
}
