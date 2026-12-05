macro getcwd buf, size {
    if buf eq rdi
    else if buf eq | buf eq 0
        xors edi
    else if buf in <rregs>
        mov rdi, buf
    else
        mov edi, buf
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
    pp 79, rax
    syscall
}
