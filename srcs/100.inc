macro times tbuf {
    if tbuf eq rdi
    else if tbuf eq | tbuf eq 0
        xors edi
    else if tbuf in <rregs>
        mov rdi, tbuf
    else
        mov edi, tbuf
    end if
    pp 100, rax
    syscall
}
