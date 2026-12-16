macro add_key typ, description, payload, plen, destringid {
    if typ eq rdi
    else if typ eq | typ eq 0
        xors edi
    else if typ in <rregs>
        mov rdi, typ
    else if typ eqtype 0 & _k_edi = _ep & _v_edi = typ
    else if typ eqtype 0
        mov edi, typ
        _kv edi, typ
    else
        mov edi, typ
    end if
    if description eq rsi
    else if description eq | description eq 0
        xors esi
    else if description in <rregs>
        mov rsi, description
    else if description eqtype 0 & _k_esi = _ep & _v_esi = description
    else if description eqtype 0
        mov esi, description
        _kv esi, description
    else
        mov esi, description
    end if
    if payload eq rdx
    else if payload eq | payload eq 0
        xors edx
    else if payload in <rregs>
        mov rdx, payload
    else if payload eqtype 0 & _k_edx = _ep & _v_edx = payload
    else if payload eqtype 0
        mov edx, payload
        _kv edx, payload
    else
        mov edx, payload
    end if
    if plen eq r10
    else if plen eq | plen eq 0
        xors r10d
    else if plen in <rregs>
        mov r10, plen
    else if plen eqtype 0 & _k_r10d = _ep & _v_r10d = plen
    else if plen eqtype 0 & plen >= -128 & plen <= 127
        pp plen, r10
        _kv r10d, plen
    else if plen eqtype 0 & (plen < 0 | plen > 0FFFFFFFFh)
        mov r10, plen
        _kv r10d, plen
    else if plen eqtype 0
        mov r10d, plen
        _kv r10d, plen
    else
        mov r10d, plen
    end if
    if destringid eq r8
    else if destringid eq | destringid eq 0
        xors r8d
    else if destringid in <rregs>
        mov r8, destringid
    else if destringid eqtype 0 & _k_r8d = _ep & _v_r8d = destringid
    else if destringid eqtype 0 & destringid >= -128 & destringid <= 127
        pp destringid, r8
        _kv r8d, destringid
    else if destringid eqtype 0 & (destringid < 0 | destringid > 0FFFFFFFFh)
        mov r8, destringid
        _kv r8d, destringid
    else if destringid eqtype 0
        mov r8d, destringid
        _kv r8d, destringid
    else
        mov r8d, destringid
    end if
    xors eax
    mov al, 248
    syscall
}
