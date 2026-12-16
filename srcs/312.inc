macro kcmp pid1, pid2, typ, idx1, idx2 {
    if pid1 eq rdi
    else if pid1 eq | pid1 eq 0
        xors edi
    else if pid1 in <rregs>
        mov rdi, pid1
    else if pid1 eqtype 0 & _k_edi = _ep & _v_edi = pid1
    else if pid1 eqtype 0 & pid1 >= -128 & pid1 <= 127
        pp pid1, rdi
        _kv edi, pid1
    else if pid1 eqtype 0 & (pid1 < 0 | pid1 > 0FFFFFFFFh)
        mov rdi, pid1
        _kv edi, pid1
    else if pid1 eqtype 0
        mov edi, pid1
        _kv edi, pid1
    else
        mov edi, pid1
    end if
    if pid2 eq rsi
    else if pid2 eq | pid2 eq 0
        xors esi
    else if pid2 in <rregs>
        mov rsi, pid2
    else if pid2 eqtype 0 & _k_esi = _ep & _v_esi = pid2
    else if pid2 eqtype 0 & pid2 >= -128 & pid2 <= 127
        pp pid2, rsi
        _kv esi, pid2
    else if pid2 eqtype 0 & (pid2 < 0 | pid2 > 0FFFFFFFFh)
        mov rsi, pid2
        _kv esi, pid2
    else if pid2 eqtype 0
        mov esi, pid2
        _kv esi, pid2
    else
        mov esi, pid2
    end if
    if typ eq rdx
    else if typ eq | typ eq 0
        xors edx
    else if typ in <rregs>
        mov rdx, typ
    else if typ eqtype 0 & _k_edx = _ep & _v_edx = typ
    else if typ eqtype 0 & typ >= -128 & typ <= 127
        pp typ, rdx
        _kv edx, typ
    else if typ eqtype 0 & (typ < 0 | typ > 0FFFFFFFFh)
        mov rdx, typ
        _kv edx, typ
    else if typ eqtype 0
        mov edx, typ
        _kv edx, typ
    else
        mov edx, typ
    end if
    if idx1 eq r10
    else if idx1 eq | idx1 eq 0
        xors r10d
    else if idx1 in <rregs>
        mov r10, idx1
    else if idx1 eqtype 0 & _k_r10d = _ep & _v_r10d = idx1
    else if idx1 eqtype 0 & idx1 >= -128 & idx1 <= 127
        pp idx1, r10
        _kv r10d, idx1
    else if idx1 eqtype 0 & (idx1 < 0 | idx1 > 0FFFFFFFFh)
        mov r10, idx1
        _kv r10d, idx1
    else if idx1 eqtype 0
        mov r10d, idx1
        _kv r10d, idx1
    else
        mov r10d, idx1
    end if
    if idx2 eq r8
    else if idx2 eq | idx2 eq 0
        xors r8d
    else if idx2 in <rregs>
        mov r8, idx2
    else if idx2 eqtype 0 & _k_r8d = _ep & _v_r8d = idx2
    else if idx2 eqtype 0 & idx2 >= -128 & idx2 <= 127
        pp idx2, r8
        _kv r8d, idx2
    else if idx2 eqtype 0 & (idx2 < 0 | idx2 > 0FFFFFFFFh)
        mov r8, idx2
        _kv r8d, idx2
    else if idx2 eqtype 0
        mov r8d, idx2
        _kv r8d, idx2
    else
        mov r8d, idx2
    end if
    mov eax, 312
    syscall
}
