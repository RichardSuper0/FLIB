macro sched_rr_get_interval pid, interval {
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
    if interval eq rsi
    else if interval eq | interval eq 0
        xors esi
    else if interval in <rregs>
        mov rsi, interval
    else if interval eqtype 0 & _k_esi = _ep & _v_esi = interval
    else if interval eqtype 0
        mov esi, interval
        _kv esi, interval
    else
        mov esi, interval
    end if
    xors eax
    mov al, 148
    syscall
}
