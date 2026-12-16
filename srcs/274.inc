macro get_robust_list pid, head_ptr, len_ptr {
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
    if head_ptr eq rsi
    else if head_ptr eq | head_ptr eq 0
        xors esi
    else if head_ptr in <rregs>
        mov rsi, head_ptr
    else if head_ptr eqtype 0 & _k_esi = _ep & _v_esi = head_ptr
    else if head_ptr eqtype 0
        mov esi, head_ptr
        _kv esi, head_ptr
    else
        mov esi, head_ptr
    end if
    if len_ptr eq rdx
    else if len_ptr eq | len_ptr eq 0
        xors edx
    else if len_ptr in <rregs>
        mov rdx, len_ptr
    else if len_ptr eqtype 0 & _k_edx = _ep & _v_edx = len_ptr
    else if len_ptr eqtype 0
        mov edx, len_ptr
        _kv edx, len_ptr
    else
        mov edx, len_ptr
    end if
    mov eax, 274
    syscall
}
