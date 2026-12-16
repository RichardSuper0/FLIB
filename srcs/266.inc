macro symlinkat oldname, newdfd, newname {
    if oldname eq rdi
    else if oldname eq | oldname eq 0
        xors edi
    else if oldname in <rregs>
        mov rdi, oldname
    else if oldname eqtype 0 & _k_edi = _ep & _v_edi = oldname
    else if oldname eqtype 0
        mov edi, oldname
        _kv edi, oldname
    else
        mov edi, oldname
    end if
    if newdfd eq rsi
    else if newdfd eq | newdfd eq 0
        xors esi
    else if newdfd in <rregs>
        mov rsi, newdfd
    else if newdfd eqtype 0 & _k_esi = _ep & _v_esi = newdfd
    else if newdfd eqtype 0 & newdfd >= -128 & newdfd <= 127
        pp newdfd, rsi
        _kv esi, newdfd
    else if newdfd eqtype 0 & (newdfd < 0 | newdfd > 0FFFFFFFFh)
        mov rsi, newdfd
        _kv esi, newdfd
    else if newdfd eqtype 0
        mov esi, newdfd
        _kv esi, newdfd
    else
        mov esi, newdfd
    end if
    if newname eq rdx
    else if newname eq | newname eq 0
        xors edx
    else if newname in <rregs>
        mov rdx, newname
    else if newname eqtype 0 & _k_edx = _ep & _v_edx = newname
    else if newname eqtype 0
        mov edx, newname
        _kv edx, newname
    else
        mov edx, newname
    end if
    mov eax, 266
    syscall
}
