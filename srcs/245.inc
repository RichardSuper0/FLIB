macro mq_getsetattr mqdes, mqstat, omqstat {
    if mqdes eq rdi
    else if mqdes eq | mqdes eq 0
        xors edi
    else if mqdes in <rregs>
        mov rdi, mqdes
    else if mqdes eqtype 0 & _k_edi = _ep & _v_edi = mqdes
    else if mqdes eqtype 0 & mqdes >= -128 & mqdes <= 127
        pp mqdes, rdi
        _kv edi, mqdes
    else if mqdes eqtype 0 & (mqdes < 0 | mqdes > 0FFFFFFFFh)
        mov rdi, mqdes
        _kv edi, mqdes
    else if mqdes eqtype 0
        mov edi, mqdes
        _kv edi, mqdes
    else
        mov edi, mqdes
    end if
    if mqstat eq rsi
    else if mqstat eq | mqstat eq 0
        xors esi
    else if mqstat in <rregs>
        mov rsi, mqstat
    else if mqstat eqtype 0 & _k_esi = _ep & _v_esi = mqstat
    else if mqstat eqtype 0
        mov esi, mqstat
        _kv esi, mqstat
    else
        mov esi, mqstat
    end if
    if omqstat eq rdx
    else if omqstat eq | omqstat eq 0
        xors edx
    else if omqstat in <rregs>
        mov rdx, omqstat
    else if omqstat eqtype 0 & _k_edx = _ep & _v_edx = omqstat
    else if omqstat eqtype 0
        mov edx, omqstat
        _kv edx, omqstat
    else
        mov edx, omqstat
    end if
    xors eax
    mov al, 245
    syscall
}
