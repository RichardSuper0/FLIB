macro sysinfo info {
    if info eq rdi
    else if info eq | info eq 0
        xors edi
    else if info in <rregs>
        mov rdi, info
    else
        mov edi, info
    end if
    pp 99, rax
    syscall
}
