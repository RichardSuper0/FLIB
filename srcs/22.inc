macro pipe fds {
    if fds eq rdi
    else if fds eq | fds eq 0
        xors edi
    else if fds in <rregs>
        mov rdi, fds
    else
        mov edi, fds
    end if
    pp 22, rax
    syscall
}
