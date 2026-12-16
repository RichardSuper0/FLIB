macro prctl option, arg2, arg3, arg4, arg5 {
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
    if arg2 eq rsi
    else if arg2 eq | arg2 eq 0
        xors esi
    else if arg2 in <rregs>
        mov rsi, arg2
    else if arg2 eqtype 0 & _k_esi = _ep & _v_esi = arg2
    else if arg2 eqtype 0 & arg2 >= -128 & arg2 <= 127
        pp arg2, rsi
        _kv esi, arg2
    else if arg2 eqtype 0 & (arg2 < 0 | arg2 > 0FFFFFFFFh)
        mov rsi, arg2
        _kv esi, arg2
    else if arg2 eqtype 0
        mov esi, arg2
        _kv esi, arg2
    else
        mov esi, arg2
    end if
    if arg3 eq rdx
    else if arg3 eq | arg3 eq 0
        xors edx
    else if arg3 in <rregs>
        mov rdx, arg3
    else if arg3 eqtype 0 & _k_edx = _ep & _v_edx = arg3
    else if arg3 eqtype 0 & arg3 >= -128 & arg3 <= 127
        pp arg3, rdx
        _kv edx, arg3
    else if arg3 eqtype 0 & (arg3 < 0 | arg3 > 0FFFFFFFFh)
        mov rdx, arg3
        _kv edx, arg3
    else if arg3 eqtype 0
        mov edx, arg3
        _kv edx, arg3
    else
        mov edx, arg3
    end if
    if arg4 eq r10
    else if arg4 eq | arg4 eq 0
        xors r10d
    else if arg4 in <rregs>
        mov r10, arg4
    else if arg4 eqtype 0 & _k_r10d = _ep & _v_r10d = arg4
    else if arg4 eqtype 0 & arg4 >= -128 & arg4 <= 127
        pp arg4, r10
        _kv r10d, arg4
    else if arg4 eqtype 0 & (arg4 < 0 | arg4 > 0FFFFFFFFh)
        mov r10, arg4
        _kv r10d, arg4
    else if arg4 eqtype 0
        mov r10d, arg4
        _kv r10d, arg4
    else
        mov r10d, arg4
    end if
    if arg5 eq r8
    else if arg5 eq | arg5 eq 0
        xors r8d
    else if arg5 in <rregs>
        mov r8, arg5
    else if arg5 eqtype 0 & _k_r8d = _ep & _v_r8d = arg5
    else if arg5 eqtype 0 & arg5 >= -128 & arg5 <= 127
        pp arg5, r8
        _kv r8d, arg5
    else if arg5 eqtype 0 & (arg5 < 0 | arg5 > 0FFFFFFFFh)
        mov r8, arg5
        _kv r8d, arg5
    else if arg5 eqtype 0
        mov r8d, arg5
        _kv r8d, arg5
    else
        mov r8d, arg5
    end if
    xors eax
    mov al, 157
    syscall
}
