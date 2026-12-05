macro fdatasync fd {
    if fd eq rdi
    else if fd eq | fd eq 0
        xors edi
    else if fd in <rregs>
        mov rdi, fd
    else if fd eqtype 0 & fd >= -128 & fd <= 127
        pp fd, rdi
    else if fd eqtype 0 & (fd < 0 | fd > 0FFFFFFFFh)
        mov rdi, fd
    else
        mov edi, fd
    end if
    pp 75, rax
    syscall
}
