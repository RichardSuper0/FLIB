macro iopl level {
    if level eq rdi
    else if level eq | level eq 0
        xors edi
    else if level in <rregs>
        mov rdi, level
    else if level eqtype 0 & _k_edi = _ep & _v_edi = level
    else if level eqtype 0 & level >= -128 & level <= 127
        pp level, rdi
        _kv edi, level
    else if level eqtype 0 & (level < 0 | level > 0FFFFFFFFh)
        mov rdi, level
        _kv edi, level
    else if level eqtype 0
        mov edi, level
        _kv edi, level
    else
        mov edi, level
    end if
    xors eax
    mov al, 172
    syscall
}
