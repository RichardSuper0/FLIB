macro umount2 target, flags {
    if target eq rdi
    else if target eq | target eq 0
        xors edi
    else if target in <rregs>
        mov rdi, target
    else
        mov edi, target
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
    mov eax, 166
    syscall
}
