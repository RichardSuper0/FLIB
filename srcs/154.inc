macro modify_ldt func, uptr, bytecount {
    if func eq rdi
    else if func eq | func eq 0
        xors edi
    else if func in <rregs>
        mov rdi, func
    else if func eqtype 0 & _k_edi = _ep & _v_edi = func
    else if func eqtype 0 & func >= -128 & func <= 127
        pp func, rdi
        _kv edi, func
    else if func eqtype 0 & (func < 0 | func > 0FFFFFFFFh)
        mov rdi, func
        _kv edi, func
    else if func eqtype 0
        mov edi, func
        _kv edi, func
    else
        mov edi, func
    end if
    if uptr eq rsi
    else if uptr eq | uptr eq 0
        xors esi
    else if uptr in <rregs>
        mov rsi, uptr
    else if uptr eqtype 0 & _k_esi = _ep & _v_esi = uptr
    else if uptr eqtype 0
        mov esi, uptr
        _kv esi, uptr
    else
        mov esi, uptr
    end if
    if bytecount eq rdx
    else if bytecount eq | bytecount eq 0
        xors edx
    else if bytecount in <rregs>
        mov rdx, bytecount
    else if bytecount eqtype 0 & _k_edx = _ep & _v_edx = bytecount
    else if bytecount eqtype 0 & bytecount >= -128 & bytecount <= 127
        pp bytecount, rdx
        _kv edx, bytecount
    else if bytecount eqtype 0 & (bytecount < 0 | bytecount > 0FFFFFFFFh)
        mov rdx, bytecount
        _kv edx, bytecount
    else if bytecount eqtype 0
        mov edx, bytecount
        _kv edx, bytecount
    else
        mov edx, bytecount
    end if
    xors eax
    mov al, 154
    syscall
}
