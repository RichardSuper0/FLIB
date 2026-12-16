macro request_key typ, description, callout_info, destringid {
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
    if callout_info eq rdx
    else if callout_info eq | callout_info eq 0
        xors edx
    else if callout_info in <rregs>
        mov rdx, callout_info
    else if callout_info eqtype 0 & _k_edx = _ep & _v_edx = callout_info
    else if callout_info eqtype 0
        mov edx, callout_info
        _kv edx, callout_info
    else
        mov edx, callout_info
    end if
    if destringid eq r10
    else if destringid eq | destringid eq 0
        xors r10d
    else if destringid in <rregs>
        mov r10, destringid
    else if destringid eqtype 0 & _k_r10d = _ep & _v_r10d = destringid
    else if destringid eqtype 0 & destringid >= -128 & destringid <= 127
        pp destringid, r10
        _kv r10d, destringid
    else if destringid eqtype 0 & (destringid < 0 | destringid > 0FFFFFFFFh)
        mov r10, destringid
        _kv r10d, destringid
    else if destringid eqtype 0
        mov r10d, destringid
        _kv r10d, destringid
    else
        mov r10d, destringid
    end if
    xors eax
    mov al, 249
    syscall
}
