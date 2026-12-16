macro sched_setscheduler pid, policy, param {
    if pid eq rdi
    else if pid eq | pid eq 0
        xors edi
    else if pid in <rregs>
        mov rdi, pid
    else if pid eqtype 0 & _k_edi = _ep & _v_edi = pid
    else if pid eqtype 0 & pid >= -128 & pid <= 127
        pp pid, rdi
        _kv edi, pid
    else if pid eqtype 0 & (pid < 0 | pid > 0FFFFFFFFh)
        mov rdi, pid
        _kv edi, pid
    else if pid eqtype 0
        mov edi, pid
        _kv edi, pid
    else
        mov edi, pid
    end if
    if policy eq rsi
    else if policy eq | policy eq 0
        xors esi
    else if policy in <rregs>
        mov rsi, policy
    else if policy eqtype 0 & _k_esi = _ep & _v_esi = policy
    else if policy eqtype 0 & policy >= -128 & policy <= 127
        pp policy, rsi
        _kv esi, policy
    else if policy eqtype 0 & (policy < 0 | policy > 0FFFFFFFFh)
        mov rsi, policy
        _kv esi, policy
    else if policy eqtype 0
        mov esi, policy
        _kv esi, policy
    else
        mov esi, policy
    end if
    if param eq rdx
    else if param eq | param eq 0
        xors edx
    else if param in <rregs>
        mov rdx, param
    else if param eqtype 0 & _k_edx = _ep & _v_edx = param
    else if param eqtype 0
        mov edx, param
        _kv edx, param
    else
        mov edx, param
    end if
    xors eax
    mov al, 144
    syscall
}
