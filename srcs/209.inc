macro io_submit ctx_id, nr, iocbpp {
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
    if nr eq rsi
    else if nr eq | nr eq 0
        xors esi
    else if nr in <rregs>
        mov rsi, nr
    else if nr eqtype 0 & _k_esi = _ep & _v_esi = nr
    else if nr eqtype 0 & nr >= -128 & nr <= 127
        pp nr, rsi
        _kv esi, nr
    else if nr eqtype 0 & (nr < 0 | nr > 0FFFFFFFFh)
        mov rsi, nr
        _kv esi, nr
    else if nr eqtype 0
        mov esi, nr
        _kv esi, nr
    else
        mov esi, nr
    end if
    if iocbpp eq rdx
    else if iocbpp eq | iocbpp eq 0
        xors edx
    else if iocbpp in <rregs>
        mov rdx, iocbpp
    else if iocbpp eqtype 0 & _k_edx = _ep & _v_edx = iocbpp
    else if iocbpp eqtype 0
        mov edx, iocbpp
        _kv edx, iocbpp
    else
        mov edx, iocbpp
    end if
    xors eax
    mov al, 209
    syscall
}
