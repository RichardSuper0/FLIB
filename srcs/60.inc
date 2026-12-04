macro exit code {
    push 60
    pop rax
    if code eq | code eq 0
        xor edi, edi
    else
        mov edi, code
    end if
    syscall
}
