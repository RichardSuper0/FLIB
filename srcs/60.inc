macro exit code {
    mov eax, 60
    if code eq | code eq 0
        xor edi, edi
    else
        mov edi, code
    end if
    syscall
}
