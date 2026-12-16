macro fchownat dfd, filename, user, group, flag {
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
    if user eq rdx
    else if user eq | user eq 0
        xors edx
    else if user in <rregs>
        mov rdx, user
    else if user eqtype 0 & _k_edx = _ep & _v_edx = user
    else if user eqtype 0 & user >= -128 & user <= 127
        pp user, rdx
        _kv edx, user
    else if user eqtype 0 & (user < 0 | user > 0FFFFFFFFh)
        mov rdx, user
        _kv edx, user
    else if user eqtype 0
        mov edx, user
        _kv edx, user
    else
        mov edx, user
    end if
    if group eq r10
    else if group eq | group eq 0
        xors r10d
    else if group in <rregs>
        mov r10, group
    else if group eqtype 0 & _k_r10d = _ep & _v_r10d = group
    else if group eqtype 0 & group >= -128 & group <= 127
        pp group, r10
        _kv r10d, group
    else if group eqtype 0 & (group < 0 | group > 0FFFFFFFFh)
        mov r10, group
        _kv r10d, group
    else if group eqtype 0
        mov r10d, group
        _kv r10d, group
    else
        mov r10d, group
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
    mov eax, 260
    syscall
}
