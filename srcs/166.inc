macro umount2 target, flags {
    if target eq rdi
    else if target eq | target eq 0
        xors edi
    else if target in <rregs>
        mov rdi, target
    else if target eqtype 0 & _k_edi = _ep & _v_edi = target
    else if target eqtype 0
        mov edi, target
        _kv edi, target
    else
        mov edi, target
    end if
    if flags eq rsi
    else if flags eq | flags eq 0
        xors esi
    else if flags in <rregs>
        mov rsi, flags
    else if flags eqtype 0 & _k_esi = _ep & _v_esi = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rsi
        _kv esi, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rsi, flags
        _kv esi, flags
    else if flags eqtype 0
        mov esi, flags
        _kv esi, flags
    else
        mov esi, flags
    end if
    xors eax
    mov al, 166
    syscall
}
