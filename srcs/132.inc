macro utime filename, tms {
    if filename eq rdi
    else if filename eq | filename eq 0
        xors edi
    else if filename in <rregs>
        mov rdi, filename
    else if filename eqtype 0 & _k_edi = _ep & _v_edi = filename
    else if filename eqtype 0
        mov edi, filename
        _kv edi, filename
    else
        mov edi, filename
    end if
    if tms eq rsi
    else if tms eq | tms eq 0
        xors esi
    else if tms in <rregs>
        mov rsi, tms
    else if tms eqtype 0 & _k_esi = _ep & _v_esi = tms
    else if tms eqtype 0
        mov esi, tms
        _kv esi, tms
    else
        mov esi, tms
    end if
    xors eax
    mov al, 132
    syscall
}
