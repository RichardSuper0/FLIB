macro clock_nanosleep clk, flags, rqtp, rmtp {
    if clk eq rdi
    else if clk eq | clk eq 0
        xors edi
    else if clk in <rregs>
        mov rdi, clk
    else if clk eqtype 0 & _k_edi = _ep & _v_edi = clk
    else if clk eqtype 0 & clk >= -128 & clk <= 127
        pp clk, rdi
        _kv edi, clk
    else if clk eqtype 0 & (clk < 0 | clk > 0FFFFFFFFh)
        mov rdi, clk
        _kv edi, clk
    else if clk eqtype 0
        mov edi, clk
        _kv edi, clk
    else
        mov edi, clk
    end if
    if flags eq rsi
    else if flags eq | flags eq 0
        xors esi
    else if flags in <rregs>
        mov rsi, flags
    else if flags eqtype 0 & _k_esi = _ep & _v_esi = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rsi
        _kv esi, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rsi, flags
        _kv esi, flags
    else if flags eqtype 0
        mov esi, flags
        _kv esi, flags
    else
        mov esi, flags
    end if
    if rqtp eq rdx
    else if rqtp eq | rqtp eq 0
        xors edx
    else if rqtp in <rregs>
        mov rdx, rqtp
    else if rqtp eqtype 0 & _k_edx = _ep & _v_edx = rqtp
    else if rqtp eqtype 0
        mov edx, rqtp
        _kv edx, rqtp
    else
        mov edx, rqtp
    end if
    if rmtp eq r10
    else if rmtp eq | rmtp eq 0
        xors r10d
    else if rmtp in <rregs>
        mov r10, rmtp
    else if rmtp eqtype 0 & _k_r10d = _ep & _v_r10d = rmtp
    else if rmtp eqtype 0
        mov r10d, rmtp
        _kv r10d, rmtp
    else
        mov r10d, rmtp
    end if
    xors eax
    mov al, 230
    syscall
}
