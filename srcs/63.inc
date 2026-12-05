macro uname buf {
    if buf eq rdi
    else if buf eq | buf eq 0
        xors edi
    else if buf in <rregs>
        mov rdi, buf
    else
        mov edi, buf
    end if
    pp 63, rax
    syscall
}
