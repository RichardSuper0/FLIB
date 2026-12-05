macro close fd {
    if fd eq 0
        xor edi, edi
    else if fd eqtype 0 & fd >= -128 & fd <= 127
        pp fd, rdi
    else if fd in <rregs>
        mov rdi, fd
    else
        mov edi, fd
    end if
    pp 3, rax
    syscall
}
