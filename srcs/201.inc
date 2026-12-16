macro time tloc {
    if tloc eq rdi
    else if tloc eq | tloc eq 0
        xors edi
    else if tloc in <rregs>
        mov rdi, tloc
    else if tloc eqtype 0 & _k_edi = _ep & _v_edi = tloc
    else if tloc eqtype 0
        mov edi, tloc
        _kv edi, tloc
    else
        mov edi, tloc
    end if
    xors eax
    mov al, 201
    syscall
}
