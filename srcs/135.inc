macro personality personality_arg {
    if personality_arg eq rdi
    else if personality_arg eq | personality_arg eq 0
        xors edi
    else if personality_arg in <rregs>
        mov rdi, personality_arg
    else if personality_arg eqtype 0 & _k_edi = _ep & _v_edi = personality_arg
    else if personality_arg eqtype 0 & personality_arg >= -128 & personality_arg <= 127
        pp personality_arg, rdi
        _kv edi, personality_arg
    else if personality_arg eqtype 0 & (personality_arg < 0 | personality_arg > 0FFFFFFFFh)
        mov rdi, personality_arg
        _kv edi, personality_arg
    else if personality_arg eqtype 0
        mov edi, personality_arg
        _kv edi, personality_arg
    else
        mov edi, personality_arg
    end if
    xors eax
    mov al, 135
    syscall
}
