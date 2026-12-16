macro mq_notify mqdes, notification {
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
    if notification eq rsi
    else if notification eq | notification eq 0
        xors esi
    else if notification in <rregs>
        mov rsi, notification
    else if notification eqtype 0 & _k_esi = _ep & _v_esi = notification
    else if notification eqtype 0
        mov esi, notification
        _kv esi, notification
    else
        mov esi, notification
    end if
    xors eax
    mov al, 244
    syscall
}
