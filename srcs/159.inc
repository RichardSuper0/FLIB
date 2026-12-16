macro adjtimex txc_p {
    if txc_p eq rdi
    else if txc_p eq | txc_p eq 0
        xors edi
    else if txc_p in <rregs>
        mov rdi, txc_p
    else if txc_p eqtype 0 & _k_edi = _ep & _v_edi = txc_p
    else if txc_p eqtype 0
        mov edi, txc_p
        _kv edi, txc_p
    else
        mov edi, txc_p
    end if
    xors eax
    mov al, 159
    syscall
}
