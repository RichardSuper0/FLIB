macro exit_group code {
    if code eq rdi
    else if code eq | code eq 0
        xors edi
    else if code in <rregs>
        mov rdi, code
    else if code eqtype 0 & code >= -128 & code <= 127
        pp code, rdi
    else if code eqtype 0 & (code < 0 | code > 0FFFFFFFFh)
        mov rdi, code
    else
        mov edi, code
    end if
    mov eax, 231
    syscall
}
