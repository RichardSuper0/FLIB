macro ioprio_set which, who, ioprio {
    if which eq rdi
    else if which eq | which eq 0
        xors edi
    else if which in <rregs>
        mov rdi, which
    else if which eqtype 0 & _k_edi = _ep & _v_edi = which
    else if which eqtype 0 & which >= -128 & which <= 127
        pp which, rdi
        _kv edi, which
    else if which eqtype 0 & (which < 0 | which > 0FFFFFFFFh)
        mov rdi, which
        _kv edi, which
    else if which eqtype 0
        mov edi, which
        _kv edi, which
    else
        mov edi, which
    end if
    if who eq rsi
    else if who eq | who eq 0
        xors esi
    else if who in <rregs>
        mov rsi, who
    else if who eqtype 0 & _k_esi = _ep & _v_esi = who
    else if who eqtype 0 & who >= -128 & who <= 127
        pp who, rsi
        _kv esi, who
    else if who eqtype 0 & (who < 0 | who > 0FFFFFFFFh)
        mov rsi, who
        _kv esi, who
    else if who eqtype 0
        mov esi, who
        _kv esi, who
    else
        mov esi, who
    end if
    if ioprio eq rdx
    else if ioprio eq | ioprio eq 0
        xors edx
    else if ioprio in <rregs>
        mov rdx, ioprio
    else if ioprio eqtype 0 & _k_edx = _ep & _v_edx = ioprio
    else if ioprio eqtype 0 & ioprio >= -128 & ioprio <= 127
        pp ioprio, rdx
        _kv edx, ioprio
    else if ioprio eqtype 0 & (ioprio < 0 | ioprio > 0FFFFFFFFh)
        mov rdx, ioprio
        _kv edx, ioprio
    else if ioprio eqtype 0
        mov edx, ioprio
        _kv edx, ioprio
    else
        mov edx, ioprio
    end if
    xors eax
    mov al, 251
    syscall
}
