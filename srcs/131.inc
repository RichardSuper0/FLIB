macro sigaltstack uss, uoss {
    if uss eq rdi
    else if uss eq | uss eq 0
        xors edi
    else if uss in <rregs>
        mov rdi, uss
    else if uss eqtype 0 & _k_edi = _ep & _v_edi = uss
    else if uss eqtype 0
        mov edi, uss
        _kv edi, uss
    else
        mov edi, uss
    end if
    if uoss eq rsi
    else if uoss eq | uoss eq 0
        xors esi
    else if uoss in <rregs>
        mov rsi, uoss
    else if uoss eqtype 0 & _k_esi = _ep & _v_esi = uoss
    else if uoss eqtype 0
        mov esi, uoss
        _kv esi, uoss
    else
        mov esi, uoss
    end if
    xors eax
    mov al, 131
    syscall
}
