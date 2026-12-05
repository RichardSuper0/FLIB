macro clone3 uargs, size {
    if uargs eq rdi
    else if uargs eq | uargs eq 0
        xors edi
    else if uargs in <rregs>
        mov rdi, uargs
    else
        mov edi, uargs
    end if
    if size eq rsi
    else if size eq | size eq 0
        xors esi
    else if size in <rregs>
        mov rsi, size
    else if size eqtype 0 & size >= -128 & size <= 127
        pp size, rsi
    else if size eqtype 0 & (size < 0 | size > 0FFFFFFFFh)
        mov rsi, size
    else
        mov esi, size
    end if
    mov eax, 435
    syscall
}
