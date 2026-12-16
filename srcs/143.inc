macro sched_getparam pid, param {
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
    if param eq rsi
    else if param eq | param eq 0
        xors esi
    else if param in <rregs>
        mov rsi, param
    else if param eqtype 0 & _k_esi = _ep & _v_esi = param
    else if param eqtype 0
        mov esi, param
        _kv esi, param
    else
        mov esi, param
    end if
    xors eax
    mov al, 143
    syscall
}
