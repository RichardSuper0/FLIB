macro sigaltstack uss, uoss {
    if uss eq rdi
    else if uss eq | uss eq 0
        xors edi
    else if uss in <rregs>
        mov rdi, uss
    else
        mov edi, uss
    end if
    if uoss eq rsi
    else if uoss eq | uoss eq 0
        xors esi
    else if uoss in <rregs>
        mov rsi, uoss
    else
        mov esi, uoss
    end if
    mov eax, 131
    syscall
}
