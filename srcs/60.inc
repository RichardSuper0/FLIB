macro exit code {
    pp 60, rax
    if code eq | code eq 0
        xor edi, edi
    else
        mov edi, code
    end if
    syscall
}
