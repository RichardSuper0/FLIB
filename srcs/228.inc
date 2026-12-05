macro clock_gettime clk, tp {
    if clk eq rdi
    else if clk eq | clk eq 0
        xors edi
    else if clk in <rregs>
        mov rdi, clk
    else if clk eqtype 0 & clk >= -128 & clk <= 127
        pp clk, rdi
    else if clk eqtype 0 & (clk < 0 | clk > 0FFFFFFFFh)
        mov rdi, clk
    else
        mov edi, clk
    end if
    if tp eq rsi
    else if tp eq | tp eq 0
        xors esi
    else if tp in <rregs>
        mov rsi, tp
    else
        mov esi, tp
    end if
    mov eax, 228
    syscall
}
