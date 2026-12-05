macro exit code {
    if code eq | code eq 0
        xor edi, edi
    else if code eqtype 0 & code >= 1 & code <= 127
        pp code, rdi
    else if code in <rregs>
        mov rdi, code
    else
        mov edi, code
    end if
    pp 60, rax
    syscall
}
