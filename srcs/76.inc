macro truncate path, length {
    if path eq rdi
    else if path eq | path eq 0
        xors edi
    else if path in <rregs>
        mov rdi, path
    else
        mov edi, path
    end if
    if length eq rsi
    else if length eq | length eq 0
        xors esi
    else if length in <rregs>
        mov rsi, length
    else if length eqtype 0 & length >= -128 & length <= 127
        pp length, rsi
    else if length eqtype 0 & (length < 0 | length > 0FFFFFFFFh)
        mov rsi, length
    else
        mov esi, length
    end if
    pp 76, rax
    syscall
}
