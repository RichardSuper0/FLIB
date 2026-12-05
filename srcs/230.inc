macro clock_nanosleep clk, flags, rqtp, rmtp {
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
    if flags eq rsi
    else if flags eq | flags eq 0
        xors esi
    else if flags in <rregs>
        mov rsi, flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rsi
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rsi, flags
    else
        mov esi, flags
    end if
    if rqtp eq rdx
    else if rqtp eq | rqtp eq 0
        xors edx
    else if rqtp in <rregs>
        mov rdx, rqtp
    else
        mov edx, rqtp
    end if
    if rmtp eq r10
    else if rmtp eq | rmtp eq 0
        xors r10d
    else if rmtp in <rregs>
        mov r10, rmtp
    else
        mov r10d, rmtp
    end if
    mov eax, 230
    syscall
}
