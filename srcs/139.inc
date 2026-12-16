macro sysfs option, arg1, arg2 {
    if option eq rdi
    else if option eq | option eq 0
        xors edi
    else if option in <rregs>
        mov rdi, option
    else if option eqtype 0 & _k_edi = _ep & _v_edi = option
    else if option eqtype 0 & option >= -128 & option <= 127
        pp option, rdi
        _kv edi, option
    else if option eqtype 0 & (option < 0 | option > 0FFFFFFFFh)
        mov rdi, option
        _kv edi, option
    else if option eqtype 0
        mov edi, option
        _kv edi, option
    else
        mov edi, option
    end if
    if arg1 eq rsi
    else if arg1 eq | arg1 eq 0
        xors esi
    else if arg1 in <rregs>
        mov rsi, arg1
    else if arg1 eqtype 0 & _k_esi = _ep & _v_esi = arg1
    else if arg1 eqtype 0 & arg1 >= -128 & arg1 <= 127
        pp arg1, rsi
        _kv esi, arg1
    else if arg1 eqtype 0 & (arg1 < 0 | arg1 > 0FFFFFFFFh)
        mov rsi, arg1
        _kv esi, arg1
    else if arg1 eqtype 0
        mov esi, arg1
        _kv esi, arg1
    else
        mov esi, arg1
    end if
    if arg2 eq rdx
    else if arg2 eq | arg2 eq 0
        xors edx
    else if arg2 in <rregs>
        mov rdx, arg2
    else if arg2 eqtype 0 & _k_edx = _ep & _v_edx = arg2
    else if arg2 eqtype 0 & arg2 >= -128 & arg2 <= 127
        pp arg2, rdx
        _kv edx, arg2
    else if arg2 eqtype 0 & (arg2 < 0 | arg2 > 0FFFFFFFFh)
        mov rdx, arg2
        _kv edx, arg2
    else if arg2 eqtype 0
        mov edx, arg2
        _kv edx, arg2
    else
        mov edx, arg2
    end if
    xors eax
    mov al, 139
    syscall
}
