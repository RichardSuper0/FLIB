macro fanotify_init flags, event_f_flags {
    if flags eq rdi
    else if flags eq | flags eq 0
        xors edi
    else if flags in <rregs>
        mov rdi, flags
    else if flags eqtype 0 & _k_edi = _ep & _v_edi = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rdi
        _kv edi, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rdi, flags
        _kv edi, flags
    else if flags eqtype 0
        mov edi, flags
        _kv edi, flags
    else
        mov edi, flags
    end if
    if event_f_flags eq rsi
    else if event_f_flags eq | event_f_flags eq 0
        xors esi
    else if event_f_flags in <rregs>
        mov rsi, event_f_flags
    else if event_f_flags eqtype 0 & _k_esi = _ep & _v_esi = event_f_flags
    else if event_f_flags eqtype 0 & event_f_flags >= -128 & event_f_flags <= 127
        pp event_f_flags, rsi
        _kv esi, event_f_flags
    else if event_f_flags eqtype 0 & (event_f_flags < 0 | event_f_flags > 0FFFFFFFFh)
        mov rsi, event_f_flags
        _kv esi, event_f_flags
    else if event_f_flags eqtype 0
        mov esi, event_f_flags
        _kv esi, event_f_flags
    else
        mov esi, event_f_flags
    end if
    mov eax, 300
    syscall
}
