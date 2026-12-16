macro landlock_add_rule ruleset_fd, rule_type, rule_attr, flags {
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
    if rule_type eq rsi
    else if rule_type eq | rule_type eq 0
        xors esi
    else if rule_type in <rregs>
        mov rsi, rule_type
    else if rule_type eqtype 0 & _k_esi = _ep & _v_esi = rule_type
    else if rule_type eqtype 0 & rule_type >= -128 & rule_type <= 127
        pp rule_type, rsi
        _kv esi, rule_type
    else if rule_type eqtype 0 & (rule_type < 0 | rule_type > 0FFFFFFFFh)
        mov rsi, rule_type
        _kv esi, rule_type
    else if rule_type eqtype 0
        mov esi, rule_type
        _kv esi, rule_type
    else
        mov esi, rule_type
    end if
    if rule_attr eq rdx
    else if rule_attr eq | rule_attr eq 0
        xors edx
    else if rule_attr in <rregs>
        mov rdx, rule_attr
    else if rule_attr eqtype 0 & _k_edx = _ep & _v_edx = rule_attr
    else if rule_attr eqtype 0
        mov edx, rule_attr
        _kv edx, rule_attr
    else
        mov edx, rule_attr
    end if
    if flags eq r10
    else if flags eq | flags eq 0
        xors r10d
    else if flags in <rregs>
        mov r10, flags
    else if flags eqtype 0 & _k_r10d = _ep & _v_r10d = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r10
        _kv r10d, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r10, flags
        _kv r10d, flags
    else if flags eqtype 0
        mov r10d, flags
        _kv r10d, flags
    else
        mov r10d, flags
    end if
    mov eax, 445
    syscall
}
