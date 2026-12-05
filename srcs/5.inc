macro fstat fd, buf {
    if fd eq 0
        xors edi
    else if fd eqtype 0 & fd >= -128 & fd <= 127
        pp fd, rdi
    else if fd in <rregs>
        mov rdi, fd
    else
        mov edi, fd
    end if
    if buf in <rregs>
        mov rsi, buf
    else
        mov esi, buf
    end if
    pp 5, rax
    syscall
}
