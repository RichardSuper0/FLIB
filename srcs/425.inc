macro io_uring_setup entries, params {
    if entries eq rdi
    else if entries eq | entries eq 0
        xors edi
    else if entries in <rregs>
        mov rdi, entries
    else if entries eqtype 0 & entries >= -128 & entries <= 127
        pp entries, rdi
    else if entries eqtype 0 & (entries < 0 | entries > 0FFFFFFFFh)
        mov rdi, entries
    else
        mov edi, entries
    end if
    if params eq rsi
    else if params eq | params eq 0
        xors esi
    else if params in <rregs>
        mov rsi, params
    else
        mov esi, params
    end if
    mov eax, 425
    syscall
}
