macro sysinfo info {
    if info eq rdi
    else if info eq | info eq 0
        xors edi
    else if info in <rregs>
        mov rdi, info
    else if info eqtype 0 & _k_edi = _ep & _v_edi = info
    else if info eqtype 0
        mov edi, info
        _kv edi, info
    else
        mov edi, info
    end if
    pp 99, rax
    syscall
}
