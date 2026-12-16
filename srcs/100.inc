macro sys_times tbuf {
    if tbuf eq rdi
    else if tbuf eq | tbuf eq 0
        xors edi
    else if tbuf in <rregs>
        mov rdi, tbuf
    else if tbuf eqtype 0 & _k_edi = _ep & _v_edi = tbuf
    else if tbuf eqtype 0
        mov edi, tbuf
        _kv edi, tbuf
    else
        mov edi, tbuf
    end if
    pp 100, rax
    syscall
}
