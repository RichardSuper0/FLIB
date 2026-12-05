macro brk addr {
    if addr eq rdi
    else if addr eq | addr eq 0
        xors edi
    else if addr in <rregs>
        mov rdi, addr
    else
        mov edi, addr
    end if
    pp 12, rax
    syscall
}
