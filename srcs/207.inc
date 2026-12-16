macro io_destroy ctx {
    if ctx eq rdi
    else if ctx eq | ctx eq 0
        xors edi
    else if ctx in <rregs>
        mov rdi, ctx
    else if ctx eqtype 0 & _k_edi = _ep & _v_edi = ctx
    else if ctx eqtype 0 & ctx >= -128 & ctx <= 127
        pp ctx, rdi
        _kv edi, ctx
    else if ctx eqtype 0 & (ctx < 0 | ctx > 0FFFFFFFFh)
        mov rdi, ctx
        _kv edi, ctx
    else if ctx eqtype 0
        mov edi, ctx
        _kv edi, ctx
    else
        mov edi, ctx
    end if
    xors eax
    mov al, 207
    syscall
}
