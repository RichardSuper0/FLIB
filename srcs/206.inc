macro io_setup nr_reqs, ctx {
    if nr_reqs eq rdi
    else if nr_reqs eq | nr_reqs eq 0
        xors edi
    else if nr_reqs in <rregs>
        mov rdi, nr_reqs
    else if nr_reqs eqtype 0 & _k_edi = _ep & _v_edi = nr_reqs
    else if nr_reqs eqtype 0 & nr_reqs >= -128 & nr_reqs <= 127
        pp nr_reqs, rdi
        _kv edi, nr_reqs
    else if nr_reqs eqtype 0 & (nr_reqs < 0 | nr_reqs > 0FFFFFFFFh)
        mov rdi, nr_reqs
        _kv edi, nr_reqs
    else if nr_reqs eqtype 0
        mov edi, nr_reqs
        _kv edi, nr_reqs
    else
        mov edi, nr_reqs
    end if
    if ctx eq rsi
    else if ctx eq | ctx eq 0
        xors esi
    else if ctx in <rregs>
        mov rsi, ctx
    else if ctx eqtype 0 & _k_esi = _ep & _v_esi = ctx
    else if ctx eqtype 0
        mov esi, ctx
        _kv esi, ctx
    else
        mov esi, ctx
    end if
    xors eax
    mov al, 206
    syscall
}
