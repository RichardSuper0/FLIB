macro timer_getoverrun timer_id {
    if timer_id eq rdi
    else if timer_id eq | timer_id eq 0
        xors edi
    else if timer_id in <rregs>
        mov rdi, timer_id
    else if timer_id eqtype 0 & _k_edi = _ep & _v_edi = timer_id
    else if timer_id eqtype 0 & timer_id >= -128 & timer_id <= 127
        pp timer_id, rdi
        _kv edi, timer_id
    else if timer_id eqtype 0 & (timer_id < 0 | timer_id > 0FFFFFFFFh)
        mov rdi, timer_id
        _kv edi, timer_id
    else if timer_id eqtype 0
        mov edi, timer_id
        _kv edi, timer_id
    else
        mov edi, timer_id
    end if
    xors eax
    mov al, 225
    syscall
}
