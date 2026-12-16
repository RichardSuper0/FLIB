macro mq_unlink name {
    if name eq rdi
    else if name eq | name eq 0
        xors edi
    else if name in <rregs>
        mov rdi, name
    else if name eqtype 0 & _k_edi = _ep & _v_edi = name
    else if name eqtype 0
        mov edi, name
        _kv edi, name
    else
        mov edi, name
    end if
    xors eax
    mov al, 241
    syscall
}
