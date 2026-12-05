macro nanosleep req, rem {
    if req eq rdi
    else if req eq | req eq 0
        xors edi
    else if req in <rregs>
        mov rdi, req
    else
        mov edi, req
    end if
    if rem eq rsi
    else if rem eq | rem eq 0
        xors esi
    else if rem in <rregs>
        mov rsi, rem
    else
        mov esi, rem
    end if
    pp 35, rax
    syscall
}
