macro futimesat dfd, filename, utimes_arg {
    if dfd eq rdi
    else if dfd eq | dfd eq 0
        xors edi
    else if dfd in <rregs>
        mov rdi, dfd
    else if dfd eqtype 0 & _k_edi = _ep & _v_edi = dfd
    else if dfd eqtype 0 & dfd >= -128 & dfd <= 127
        pp dfd, rdi
        _kv edi, dfd
    else if dfd eqtype 0 & (dfd < 0 | dfd > 0FFFFFFFFh)
        mov rdi, dfd
        _kv edi, dfd
    else if dfd eqtype 0
        mov edi, dfd
        _kv edi, dfd
    else
        mov edi, dfd
    end if
    if filename eq rsi
    else if filename eq | filename eq 0
        xors esi
    else if filename in <rregs>
        mov rsi, filename
    else if filename eqtype 0 & _k_esi = _ep & _v_esi = filename
    else if filename eqtype 0
        mov esi, filename
        _kv esi, filename
    else
        mov esi, filename
    end if
    if utimes_arg eq rdx
    else if utimes_arg eq | utimes_arg eq 0
        xors edx
    else if utimes_arg in <rregs>
        mov rdx, utimes_arg
    else if utimes_arg eqtype 0 & _k_edx = _ep & _v_edx = utimes_arg
    else if utimes_arg eqtype 0
        mov edx, utimes_arg
        _kv edx, utimes_arg
    else
        mov edx, utimes_arg
    end if
    mov eax, 261
    syscall
}
