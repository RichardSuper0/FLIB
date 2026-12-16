macro io_pgetevents ctx_id, min_nr, nr, events, timeout, sig {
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
    if min_nr eq rsi
    else if min_nr eq | min_nr eq 0
        xors esi
    else if min_nr in <rregs>
        mov rsi, min_nr
    else if min_nr eqtype 0 & _k_esi = _ep & _v_esi = min_nr
    else if min_nr eqtype 0 & min_nr >= -128 & min_nr <= 127
        pp min_nr, rsi
        _kv esi, min_nr
    else if min_nr eqtype 0 & (min_nr < 0 | min_nr > 0FFFFFFFFh)
        mov rsi, min_nr
        _kv esi, min_nr
    else if min_nr eqtype 0
        mov esi, min_nr
        _kv esi, min_nr
    else
        mov esi, min_nr
    end if
    if nr eq rdx
    else if nr eq | nr eq 0
        xors edx
    else if nr in <rregs>
        mov rdx, nr
    else if nr eqtype 0 & _k_edx = _ep & _v_edx = nr
    else if nr eqtype 0 & nr >= -128 & nr <= 127
        pp nr, rdx
        _kv edx, nr
    else if nr eqtype 0 & (nr < 0 | nr > 0FFFFFFFFh)
        mov rdx, nr
        _kv edx, nr
    else if nr eqtype 0
        mov edx, nr
        _kv edx, nr
    else
        mov edx, nr
    end if
    if events eq r10
    else if events eq | events eq 0
        xors r10d
    else if events in <rregs>
        mov r10, events
    else if events eqtype 0 & _k_r10d = _ep & _v_r10d = events
    else if events eqtype 0
        mov r10d, events
        _kv r10d, events
    else
        mov r10d, events
    end if
    if timeout eq r8
    else if timeout eq | timeout eq 0
        xors r8d
    else if timeout in <rregs>
        mov r8, timeout
    else if timeout eqtype 0 & _k_r8d = _ep & _v_r8d = timeout
    else if timeout eqtype 0
        mov r8d, timeout
        _kv r8d, timeout
    else
        mov r8d, timeout
    end if
    if sig eq r9
    else if sig eq | sig eq 0
        xors r9d
    else if sig in <rregs>
        mov r9, sig
    else if sig eqtype 0 & _k_r9d = _ep & _v_r9d = sig
    else if sig eqtype 0
        mov r9d, sig
        _kv r9d, sig
    else
        mov r9d, sig
    end if
    mov eax, 333
    syscall
}
