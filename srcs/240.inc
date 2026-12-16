macro mq_open name, oflag, mode, attr {
    if name eq rdi
    else if name eq | name eq 0
        xors edi
    else if name in <rregs>
        mov rdi, name
    else if name eqtype 0 & _k_edi = _ep & _v_edi = name
    else if name eqtype 0
        mov edi, name
        _kv edi, name
    else
        mov edi, name
    end if
    if oflag eq rsi
    else if oflag eq | oflag eq 0
        xors esi
    else if oflag in <rregs>
        mov rsi, oflag
    else if oflag eqtype 0 & _k_esi = _ep & _v_esi = oflag
    else if oflag eqtype 0 & oflag >= -128 & oflag <= 127
        pp oflag, rsi
        _kv esi, oflag
    else if oflag eqtype 0 & (oflag < 0 | oflag > 0FFFFFFFFh)
        mov rsi, oflag
        _kv esi, oflag
    else if oflag eqtype 0
        mov esi, oflag
        _kv esi, oflag
    else
        mov esi, oflag
    end if
    if mode eq rdx
    else if mode eq | mode eq 0
        xors edx
    else if mode in <rregs>
        mov rdx, mode
    else if mode eqtype 0 & _k_edx = _ep & _v_edx = mode
    else if mode eqtype 0 & mode >= -128 & mode <= 127
        pp mode, rdx
        _kv edx, mode
    else if mode eqtype 0 & (mode < 0 | mode > 0FFFFFFFFh)
        mov rdx, mode
        _kv edx, mode
    else if mode eqtype 0
        mov edx, mode
        _kv edx, mode
    else
        mov edx, mode
    end if
    if attr eq r10
    else if attr eq | attr eq 0
        xors r10d
    else if attr in <rregs>
        mov r10, attr
    else if attr eqtype 0 & _k_r10d = _ep & _v_r10d = attr
    else if attr eqtype 0
        mov r10d, attr
        _kv r10d, attr
    else
        mov r10d, attr
    end if
    xors eax
    mov al, 240
    syscall
}
