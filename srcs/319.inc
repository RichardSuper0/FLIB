macro memfd_create name, flags {
    if name eq rdi
    else if name eq | name eq 0
        xors edi
    else if name in <rregs>
        mov rdi, name
    else
        mov edi, name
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
    mov eax, 319
    syscall
}
