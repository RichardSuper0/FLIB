macro clock_settime which_clock, tp {
    if which_clock eq rdi
    else if which_clock eq | which_clock eq 0
        xors edi
    else if which_clock in <rregs>
        mov rdi, which_clock
    else if which_clock eqtype 0 & _k_edi = _ep & _v_edi = which_clock
    else if which_clock eqtype 0 & which_clock >= -128 & which_clock <= 127
        pp which_clock, rdi
        _kv edi, which_clock
    else if which_clock eqtype 0 & (which_clock < 0 | which_clock > 0FFFFFFFFh)
        mov rdi, which_clock
        _kv edi, which_clock
    else if which_clock eqtype 0
        mov edi, which_clock
        _kv edi, which_clock
    else
        mov edi, which_clock
    end if
    if tp eq rsi
    else if tp eq | tp eq 0
        xors esi
    else if tp in <rregs>
        mov rsi, tp
    else if tp eqtype 0 & _k_esi = _ep & _v_esi = tp
    else if tp eqtype 0
        mov esi, tp
        _kv esi, tp
    else
        mov esi, tp
    end if
    xors eax
    mov al, 227
    syscall
}
