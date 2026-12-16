macro timer_settime timer_id, flags, new_setting, old_setting {
    if timer_id eq rdi
    else if timer_id eq | timer_id eq 0
        xors edi
    else if timer_id in <rregs>
        mov rdi, timer_id
    else if timer_id eqtype 0 & _k_edi = _ep & _v_edi = timer_id
    else if timer_id eqtype 0 & timer_id >= -128 & timer_id <= 127
        pp timer_id, rdi
        _kv edi, timer_id
    else if timer_id eqtype 0 & (timer_id < 0 | timer_id > 0FFFFFFFFh)
        mov rdi, timer_id
        _kv edi, timer_id
    else if timer_id eqtype 0
        mov edi, timer_id
        _kv edi, timer_id
    else
        mov edi, timer_id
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
    if new_setting eq rdx
    else if new_setting eq | new_setting eq 0
        xors edx
    else if new_setting in <rregs>
        mov rdx, new_setting
    else if new_setting eqtype 0 & _k_edx = _ep & _v_edx = new_setting
    else if new_setting eqtype 0
        mov edx, new_setting
        _kv edx, new_setting
    else
        mov edx, new_setting
    end if
    if old_setting eq r10
    else if old_setting eq | old_setting eq 0
        xors r10d
    else if old_setting in <rregs>
        mov r10, old_setting
    else if old_setting eqtype 0 & _k_r10d = _ep & _v_r10d = old_setting
    else if old_setting eqtype 0
        mov r10d, old_setting
        _kv r10d, old_setting
    else
        mov r10d, old_setting
    end if
    xors eax
    mov al, 223
    syscall
}
