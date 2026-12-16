macro set_tid_address tidptr {
    if tidptr eq rdi
    else if tidptr eq | tidptr eq 0
        xors edi
    else if tidptr in <rregs>
        mov rdi, tidptr
    else if tidptr eqtype 0 & _k_edi = _ep & _v_edi = tidptr
    else if tidptr eqtype 0
        mov edi, tidptr
        _kv edi, tidptr
    else
        mov edi, tidptr
    end if
    xors eax
    mov al, 218
    syscall
}
