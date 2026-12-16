macro io_cancel ctx_id, iocb, result {
    if ctx_id eq rdi
    else if ctx_id eq | ctx_id eq 0
        xors edi
    else if ctx_id in <rregs>
        mov rdi, ctx_id
    else if ctx_id eqtype 0 & _k_edi = _ep & _v_edi = ctx_id
    else if ctx_id eqtype 0 & ctx_id >= -128 & ctx_id <= 127
        pp ctx_id, rdi
        _kv edi, ctx_id
    else if ctx_id eqtype 0 & (ctx_id < 0 | ctx_id > 0FFFFFFFFh)
        mov rdi, ctx_id
        _kv edi, ctx_id
    else if ctx_id eqtype 0
        mov edi, ctx_id
        _kv edi, ctx_id
    else
        mov edi, ctx_id
    end if
    if iocb eq rsi
    else if iocb eq | iocb eq 0
        xors esi
    else if iocb in <rregs>
        mov rsi, iocb
    else if iocb eqtype 0 & _k_esi = _ep & _v_esi = iocb
    else if iocb eqtype 0
        mov esi, iocb
        _kv esi, iocb
    else
        mov esi, iocb
    end if
    if result eq rdx
    else if result eq | result eq 0
        xors edx
    else if result in <rregs>
        mov rdx, result
    else if result eqtype 0 & _k_edx = _ep & _v_edx = result
    else if result eqtype 0
        mov edx, result
        _kv edx, result
    else
        mov edx, result
    end if
    xors eax
    mov al, 210
    syscall
}
