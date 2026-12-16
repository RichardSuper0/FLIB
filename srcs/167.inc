macro swapon specialfile, swap_flags {
    if specialfile eq rdi
    else if specialfile eq | specialfile eq 0
        xors edi
    else if specialfile in <rregs>
        mov rdi, specialfile
    else if specialfile eqtype 0 & _k_edi = _ep & _v_edi = specialfile
    else if specialfile eqtype 0
        mov edi, specialfile
        _kv edi, specialfile
    else
        mov edi, specialfile
    end if
    if swap_flags eq rsi
    else if swap_flags eq | swap_flags eq 0
        xors esi
    else if swap_flags in <rregs>
        mov rsi, swap_flags
    else if swap_flags eqtype 0 & _k_esi = _ep & _v_esi = swap_flags
    else if swap_flags eqtype 0 & swap_flags >= -128 & swap_flags <= 127
        pp swap_flags, rsi
        _kv esi, swap_flags
    else if swap_flags eqtype 0 & (swap_flags < 0 | swap_flags > 0FFFFFFFFh)
        mov rsi, swap_flags
        _kv esi, swap_flags
    else if swap_flags eqtype 0
        mov esi, swap_flags
        _kv esi, swap_flags
    else
        mov esi, swap_flags
    end if
    xors eax
    mov al, 167
    syscall
}
