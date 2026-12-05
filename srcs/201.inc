macro time tloc {
    if tloc eq rdi
    else if tloc eq | tloc eq 0
        xors edi
    else if tloc in <rregs>
        mov rdi, tloc
    else
        mov edi, tloc
    end if
    mov eax, 201
    syscall
}
