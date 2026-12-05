macro eventfd2 count, flags {
    if count eq rdi
    else if count eq | count eq 0
        xors edi
    else if count in <rregs>
        mov rdi, count
    else if count eqtype 0 & count >= -128 & count <= 127
        pp count, rdi
    else if count eqtype 0 & (count < 0 | count > 0FFFFFFFFh)
        mov rdi, count
    else
        mov edi, count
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
    mov eax, 290
    syscall
}
