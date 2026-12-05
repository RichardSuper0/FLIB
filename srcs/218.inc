macro set_tid_address tidptr {
    if tidptr eq rdi
    else if tidptr eq | tidptr eq 0
        xors edi
    else if tidptr in <rregs>
        mov rdi, tidptr
    else
        mov edi, tidptr
    end if
    mov eax, 218
    syscall
}
