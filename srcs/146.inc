macro sched_get_priority_max policy {
    if policy eq rdi
    else if policy eq | policy eq 0
        xors edi
    else if policy in <rregs>
        mov rdi, policy
    else if policy eqtype 0 & _k_edi = _ep & _v_edi = policy
    else if policy eqtype 0 & policy >= -128 & policy <= 127
        pp policy, rdi
        _kv edi, policy
    else if policy eqtype 0 & (policy < 0 | policy > 0FFFFFFFFh)
        mov rdi, policy
        _kv edi, policy
    else if policy eqtype 0
        mov edi, policy
        _kv edi, policy
    else
        mov edi, policy
    end if
    xors eax
    mov al, 146
    syscall
}
