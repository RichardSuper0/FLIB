macro waitid which, pid, infop, options, ru {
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
    if pid eq rsi
    else if pid eq | pid eq 0
        xors esi
    else if pid in <rregs>
        mov rsi, pid
    else if pid eqtype 0 & _k_esi = _ep & _v_esi = pid
    else if pid eqtype 0 & pid >= -128 & pid <= 127
        pp pid, rsi
        _kv esi, pid
    else if pid eqtype 0 & (pid < 0 | pid > 0FFFFFFFFh)
        mov rsi, pid
        _kv esi, pid
    else if pid eqtype 0
        mov esi, pid
        _kv esi, pid
    else
        mov esi, pid
    end if
    if infop eq rdx
    else if infop eq | infop eq 0
        xors edx
    else if infop in <rregs>
        mov rdx, infop
    else if infop eqtype 0 & _k_edx = _ep & _v_edx = infop
    else if infop eqtype 0
        mov edx, infop
        _kv edx, infop
    else
        mov edx, infop
    end if
    if options eq r10
    else if options eq | options eq 0
        xors r10d
    else if options in <rregs>
        mov r10, options
    else if options eqtype 0 & _k_r10d = _ep & _v_r10d = options
    else if options eqtype 0 & options >= -128 & options <= 127
        pp options, r10
        _kv r10d, options
    else if options eqtype 0 & (options < 0 | options > 0FFFFFFFFh)
        mov r10, options
        _kv r10d, options
    else if options eqtype 0
        mov r10d, options
        _kv r10d, options
    else
        mov r10d, options
    end if
    if ru eq r8
    else if ru eq | ru eq 0
        xors r8d
    else if ru in <rregs>
        mov r8, ru
    else if ru eqtype 0 & _k_r8d = _ep & _v_r8d = ru
    else if ru eqtype 0
        mov r8d, ru
        _kv r8d, ru
    else
        mov r8d, ru
    end if
    xors eax
    mov al, 247
    syscall
}
