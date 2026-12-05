macro open file, flags, mode {
    if file in <rregs>
        mov rdi, file
    else
        mov edi, file
    end if
    if flags eq | flags eq 0
        xor esi, esi
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rsi
    else if flags in <rregs>
        mov rsi, flags
    else
        mov esi, flags
    end if
    if mode eq | mode eq 0
        xor edx, edx
    else if mode eqtype 0 & mode >= -128 & mode <= 127
        pp mode, rdx
    else if mode in <rregs>
        mov rdx, mode
    else
        mov edx, mode
    end if
    pp 2, rax
    syscall
}
