macro name_to_handle_at dfd, name, handle, mnt_id, flag {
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
    if name eq rsi
    else if name eq | name eq 0
        xors esi
    else if name in <rregs>
        mov rsi, name
    else if name eqtype 0 & _k_esi = _ep & _v_esi = name
    else if name eqtype 0
        mov esi, name
        _kv esi, name
    else
        mov esi, name
    end if
    if handle eq rdx
    else if handle eq | handle eq 0
        xors edx
    else if handle in <rregs>
        mov rdx, handle
    else if handle eqtype 0 & _k_edx = _ep & _v_edx = handle
    else if handle eqtype 0
        mov edx, handle
        _kv edx, handle
    else
        mov edx, handle
    end if
    if mnt_id eq r10
    else if mnt_id eq | mnt_id eq 0
        xors r10d
    else if mnt_id in <rregs>
        mov r10, mnt_id
    else if mnt_id eqtype 0 & _k_r10d = _ep & _v_r10d = mnt_id
    else if mnt_id eqtype 0
        mov r10d, mnt_id
        _kv r10d, mnt_id
    else
        mov r10d, mnt_id
    end if
    if flag eq r8
    else if flag eq | flag eq 0
        xors r8d
    else if flag in <rregs>
        mov r8, flag
    else if flag eqtype 0 & _k_r8d = _ep & _v_r8d = flag
    else if flag eqtype 0 & flag >= -128 & flag <= 127
        pp flag, r8
        _kv r8d, flag
    else if flag eqtype 0 & (flag < 0 | flag > 0FFFFFFFFh)
        mov r8, flag
        _kv r8d, flag
    else if flag eqtype 0
        mov r8d, flag
        _kv r8d, flag
    else
        mov r8d, flag
    end if
    mov eax, 303
    syscall
}
