macro landlock_restrict_self ruleset_fd, flags {
    if ruleset_fd eq rdi
    else if ruleset_fd eq | ruleset_fd eq 0
        xors edi
    else if ruleset_fd in <rregs>
        mov rdi, ruleset_fd
    else if ruleset_fd eqtype 0 & _k_edi = _ep & _v_edi = ruleset_fd
    else if ruleset_fd eqtype 0 & ruleset_fd >= -128 & ruleset_fd <= 127
        pp ruleset_fd, rdi
        _kv edi, ruleset_fd
    else if ruleset_fd eqtype 0 & (ruleset_fd < 0 | ruleset_fd > 0FFFFFFFFh)
        mov rdi, ruleset_fd
        _kv edi, ruleset_fd
    else if ruleset_fd eqtype 0
        mov edi, ruleset_fd
        _kv edi, ruleset_fd
    else
        mov edi, ruleset_fd
    end if
    if flags eq rsi
    else if flags eq | flags eq 0
        xors esi
    else if flags in <rregs>
        mov rsi, flags
    else if flags eqtype 0 & _k_esi = _ep & _v_esi = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rsi
        _kv esi, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rsi, flags
        _kv esi, flags
    else if flags eqtype 0
        mov esi, flags
        _kv esi, flags
    else
        mov esi, flags
    end if
    mov eax, 446
    syscall
}
