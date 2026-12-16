macro pivot_root new_root, put_old {
    if new_root eq rdi
    else if new_root eq | new_root eq 0
        xors edi
    else if new_root in <rregs>
        mov rdi, new_root
    else if new_root eqtype 0 & _k_edi = _ep & _v_edi = new_root
    else if new_root eqtype 0
        mov edi, new_root
        _kv edi, new_root
    else
        mov edi, new_root
    end if
    if put_old eq rsi
    else if put_old eq | put_old eq 0
        xors esi
    else if put_old in <rregs>
        mov rsi, put_old
    else if put_old eqtype 0 & _k_esi = _ep & _v_esi = put_old
    else if put_old eqtype 0
        mov esi, put_old
        _kv esi, put_old
    else
        mov esi, put_old
    end if
    xors eax
    mov al, 155
    syscall
}
