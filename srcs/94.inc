macro lchown file, user, group {
    if file eq rdi
    else if file eq | file eq 0
        xors edi
    else if file in <rregs>
        mov rdi, file
    else if file eqtype 0 & _k_edi = _ep & _v_edi = file
    else if file eqtype 0
        mov edi, file
        _kv edi, file
    else
        mov edi, file
    end if
    if user eq rsi
    else if user eq | user eq 0
        xors esi
    else if user in <rregs>
        mov rsi, user
    else if user eqtype 0 & _k_esi = _ep & _v_esi = user
    else if user eqtype 0 & user >= -128 & user <= 127
        pp user, rsi
        _kv esi, user
    else if user eqtype 0 & (user < 0 | user > 0FFFFFFFFh)
        mov rsi, user
        _kv esi, user
    else if user eqtype 0
        mov esi, user
        _kv esi, user
    else
        mov esi, user
    end if
    if group eq rdx
    else if group eq | group eq 0
        xors edx
    else if group in <rregs>
        mov rdx, group
    else if group eqtype 0 & _k_edx = _ep & _v_edx = group
    else if group eqtype 0 & group >= -128 & group <= 127
        pp group, rdx
        _kv edx, group
    else if group eqtype 0 & (group < 0 | group > 0FFFFFFFFh)
        mov rdx, group
        _kv edx, group
    else if group eqtype 0
        mov edx, group
        _kv edx, group
    else
        mov edx, group
    end if
    pp 94, rax
    syscall
}
