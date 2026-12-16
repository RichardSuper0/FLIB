macro clock_adjtime which_clock, tx {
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
    if tx eq rsi
    else if tx eq | tx eq 0
        xors esi
    else if tx in <rregs>
        mov rsi, tx
    else if tx eqtype 0 & _k_esi = _ep & _v_esi = tx
    else if tx eqtype 0
        mov esi, tx
        _kv esi, tx
    else
        mov esi, tx
    end if
    mov eax, 305
    syscall
}
