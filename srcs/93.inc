macro fchown fd, user, group {
    if fd eq rdi
    else if fd eq | fd eq 0
        xors edi
    else if fd in <rregs>
        mov rdi, fd
    else if fd eqtype 0 & _k_edi = _ep & _v_edi = fd
    else if fd eqtype 0 & fd >= -128 & fd <= 127
        pp fd, rdi
        _kv edi, fd
    else if fd eqtype 0 & (fd < 0 | fd > 0FFFFFFFFh)
        mov rdi, fd
        _kv edi, fd
    else if fd eqtype 0
        mov edi, fd
        _kv edi, fd
    else
        mov edi, fd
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
    pp 93, rax
    syscall
}
