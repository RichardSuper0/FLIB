macro getgroups gidsetsize, grouplist {
    if gidsetsize eq rdi
    else if gidsetsize eq | gidsetsize eq 0
        xors edi
    else if gidsetsize in <rregs>
        mov rdi, gidsetsize
    else if gidsetsize eqtype 0 & _k_edi = _ep & _v_edi = gidsetsize
    else if gidsetsize eqtype 0 & gidsetsize >= -128 & gidsetsize <= 127
        pp gidsetsize, rdi
        _kv edi, gidsetsize
    else if gidsetsize eqtype 0 & (gidsetsize < 0 | gidsetsize > 0FFFFFFFFh)
        mov rdi, gidsetsize
        _kv edi, gidsetsize
    else if gidsetsize eqtype 0
        mov edi, gidsetsize
        _kv edi, gidsetsize
    else
        mov edi, gidsetsize
    end if
    if grouplist eq rsi
    else if grouplist eq | grouplist eq 0
        xors esi
    else if grouplist in <rregs>
        mov rsi, grouplist
    else if grouplist eqtype 0 & _k_esi = _ep & _v_esi = grouplist
    else if grouplist eqtype 0
        mov esi, grouplist
        _kv esi, grouplist
    else
        mov esi, grouplist
    end if
    pp 115, rax
    syscall
}
