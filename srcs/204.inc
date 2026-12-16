macro sched_getaffinity pid, len, user_mask_ptr {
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
    if len eq rsi
    else if len eq | len eq 0
        xors esi
    else if len in <rregs>
        mov rsi, len
    else if len eqtype 0 & _k_esi = _ep & _v_esi = len
    else if len eqtype 0 & len >= -128 & len <= 127
        pp len, rsi
        _kv esi, len
    else if len eqtype 0 & (len < 0 | len > 0FFFFFFFFh)
        mov rsi, len
        _kv esi, len
    else if len eqtype 0
        mov esi, len
        _kv esi, len
    else
        mov esi, len
    end if
    if user_mask_ptr eq rdx
    else if user_mask_ptr eq | user_mask_ptr eq 0
        xors edx
    else if user_mask_ptr in <rregs>
        mov rdx, user_mask_ptr
    else if user_mask_ptr eqtype 0 & _k_edx = _ep & _v_edx = user_mask_ptr
    else if user_mask_ptr eqtype 0
        mov edx, user_mask_ptr
        _kv edx, user_mask_ptr
    else
        mov edx, user_mask_ptr
    end if
    xors eax
    mov al, 204
    syscall
}
