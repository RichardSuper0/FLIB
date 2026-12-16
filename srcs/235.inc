macro utimes filename, utimes_arg {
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
    if utimes_arg eq rsi
    else if utimes_arg eq | utimes_arg eq 0
        xors esi
    else if utimes_arg in <rregs>
        mov rsi, utimes_arg
    else if utimes_arg eqtype 0 & _k_esi = _ep & _v_esi = utimes_arg
    else if utimes_arg eqtype 0
        mov esi, utimes_arg
        _kv esi, utimes_arg
    else
        mov esi, utimes_arg
    end if
    xors eax
    mov al, 235
    syscall
}
