macro lstat file, buf {
    if file eq rdi
    else if file eq | file eq 0
        xors edi
    else if file in <rregs>
        mov rdi, file
    else
        mov edi, file
    end if
    if buf eq rsi
    else if buf eq | buf eq 0
        xors esi
    else if buf in <rregs>
        mov rsi, buf
    else
        mov esi, buf
    end if
    pp 6, rax
    syscall
}
