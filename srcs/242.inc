macro mq_timedsend mqdes, msg_ptr, msg_len, msg_prio, abs_timeout {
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
    if msg_ptr eq rsi
    else if msg_ptr eq | msg_ptr eq 0
        xors esi
    else if msg_ptr in <rregs>
        mov rsi, msg_ptr
    else if msg_ptr eqtype 0 & _k_esi = _ep & _v_esi = msg_ptr
    else if msg_ptr eqtype 0
        mov esi, msg_ptr
        _kv esi, msg_ptr
    else
        mov esi, msg_ptr
    end if
    if msg_len eq rdx
    else if msg_len eq | msg_len eq 0
        xors edx
    else if msg_len in <rregs>
        mov rdx, msg_len
    else if msg_len eqtype 0 & _k_edx = _ep & _v_edx = msg_len
    else if msg_len eqtype 0 & msg_len >= -128 & msg_len <= 127
        pp msg_len, rdx
        _kv edx, msg_len
    else if msg_len eqtype 0 & (msg_len < 0 | msg_len > 0FFFFFFFFh)
        mov rdx, msg_len
        _kv edx, msg_len
    else if msg_len eqtype 0
        mov edx, msg_len
        _kv edx, msg_len
    else
        mov edx, msg_len
    end if
    if msg_prio eq r10
    else if msg_prio eq | msg_prio eq 0
        xors r10d
    else if msg_prio in <rregs>
        mov r10, msg_prio
    else if msg_prio eqtype 0 & _k_r10d = _ep & _v_r10d = msg_prio
    else if msg_prio eqtype 0 & msg_prio >= -128 & msg_prio <= 127
        pp msg_prio, r10
        _kv r10d, msg_prio
    else if msg_prio eqtype 0 & (msg_prio < 0 | msg_prio > 0FFFFFFFFh)
        mov r10, msg_prio
        _kv r10d, msg_prio
    else if msg_prio eqtype 0
        mov r10d, msg_prio
        _kv r10d, msg_prio
    else
        mov r10d, msg_prio
    end if
    if abs_timeout eq r8
    else if abs_timeout eq | abs_timeout eq 0
        xors r8d
    else if abs_timeout in <rregs>
        mov r8, abs_timeout
    else if abs_timeout eqtype 0 & _k_r8d = _ep & _v_r8d = abs_timeout
    else if abs_timeout eqtype 0
        mov r8d, abs_timeout
        _kv r8d, abs_timeout
    else
        mov r8d, abs_timeout
    end if
    xors eax
    mov al, 242
    syscall
}
