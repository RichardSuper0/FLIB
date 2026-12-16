macro timer_create which_clock, timer_event_spec, created_timer_id {
    if which_clock eq rdi
    else if which_clock eq | which_clock eq 0
        xors edi
    else if which_clock in <rregs>
        mov rdi, which_clock
    else if which_clock eqtype 0 & _k_edi = _ep & _v_edi = which_clock
    else if which_clock eqtype 0 & which_clock >= -128 & which_clock <= 127
        pp which_clock, rdi
        _kv edi, which_clock
    else if which_clock eqtype 0 & (which_clock < 0 | which_clock > 0FFFFFFFFh)
        mov rdi, which_clock
        _kv edi, which_clock
    else if which_clock eqtype 0
        mov edi, which_clock
        _kv edi, which_clock
    else
        mov edi, which_clock
    end if
    if timer_event_spec eq rsi
    else if timer_event_spec eq | timer_event_spec eq 0
        xors esi
    else if timer_event_spec in <rregs>
        mov rsi, timer_event_spec
    else if timer_event_spec eqtype 0 & _k_esi = _ep & _v_esi = timer_event_spec
    else if timer_event_spec eqtype 0
        mov esi, timer_event_spec
        _kv esi, timer_event_spec
    else
        mov esi, timer_event_spec
    end if
    if created_timer_id eq rdx
    else if created_timer_id eq | created_timer_id eq 0
        xors edx
    else if created_timer_id in <rregs>
        mov rdx, created_timer_id
    else if created_timer_id eqtype 0 & _k_edx = _ep & _v_edx = created_timer_id
    else if created_timer_id eqtype 0
        mov edx, created_timer_id
        _kv edx, created_timer_id
    else
        mov edx, created_timer_id
    end if
    xors eax
    mov al, 222
    syscall
}
