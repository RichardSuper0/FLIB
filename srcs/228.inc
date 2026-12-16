macro clock_gettime clk, tp {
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
    mov al, 228
    syscall
}
