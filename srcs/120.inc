macro getresgid rgid, egid, sgid {
    if rgid eq rdi
    else if rgid eq | rgid eq 0
        xors edi
    else if rgid in <rregs>
        mov rdi, rgid
    else if rgid eqtype 0 & _k_edi = _ep & _v_edi = rgid
    else if rgid eqtype 0
        mov edi, rgid
        _kv edi, rgid
    else
        mov edi, rgid
    end if
    if egid eq rsi
    else if egid eq | egid eq 0
        xors esi
    else if egid in <rregs>
        mov rsi, egid
    else if egid eqtype 0 & _k_esi = _ep & _v_esi = egid
    else if egid eqtype 0
        mov esi, egid
        _kv esi, egid
    else
        mov esi, egid
    end if
    if sgid eq rdx
    else if sgid eq | sgid eq 0
        xors edx
    else if sgid in <rregs>
        mov rdx, sgid
    else if sgid eqtype 0 & _k_edx = _ep & _v_edx = sgid
    else if sgid eqtype 0
        mov edx, sgid
        _kv edx, sgid
    else
        mov edx, sgid
    end if
    pp 120, rax
    syscall
}
