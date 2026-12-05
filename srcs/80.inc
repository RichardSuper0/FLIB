macro chdir path {
    if path eq rdi
    else if path eq | path eq 0
        xors edi
    else if path in <rregs>
        mov rdi, path
    else
        mov edi, path
    end if
    pp 80, rax
    syscall
}
