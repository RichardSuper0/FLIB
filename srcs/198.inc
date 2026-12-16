macro lremovexattr path, name {
    if path eq rdi
    else if path eq | path eq 0
        xors edi
    else if path in <rregs>
        mov rdi, path
    else if path eqtype 0 & _k_edi = _ep & _v_edi = path
    else if path eqtype 0
        mov edi, path
        _kv edi, path
    else
        mov edi, path
    end if
    if name eq rsi
    else if name eq | name eq 0
        xors esi
    else if name in <rregs>
        mov rsi, name
    else if name eqtype 0 & _k_esi = _ep & _v_esi = name
    else if name eqtype 0
        mov esi, name
        _kv esi, name
    else
        mov esi, name
    end if
    xors eax
    mov al, 198
    syscall
}
