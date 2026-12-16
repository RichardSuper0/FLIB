macro swapoff specialfile {
    if specialfile eq rdi
    else if specialfile eq | specialfile eq 0
        xors edi
    else if specialfile in <rregs>
        mov rdi, specialfile
    else if specialfile eqtype 0 & _k_edi = _ep & _v_edi = specialfile
    else if specialfile eqtype 0
        mov edi, specialfile
        _kv edi, specialfile
    else
        mov edi, specialfile
    end if
    xors eax
    mov al, 168
    syscall
}
