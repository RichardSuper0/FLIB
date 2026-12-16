macro listen fd, backlog {
    if fd eq rdi
    else if fd eq | fd eq 0
        xors edi
    else if fd in <rregs>
        mov rdi, fd
    else if fd eqtype 0 & _k_edi = _ep & _v_edi = fd
    else if fd eqtype 0 & fd >= -128 & fd <= 127
        pp fd, rdi
        _kv edi, fd
    else if fd eqtype 0 & (fd < 0 | fd > 0FFFFFFFFh)
        mov rdi, fd
        _kv edi, fd
    else if fd eqtype 0
        mov edi, fd
        _kv edi, fd
    else
        mov edi, fd
    end if
    if backlog eq rsi
    else if backlog eq | backlog eq 0
        xors esi
    else if backlog in <rregs>
        mov rsi, backlog
    else if backlog eqtype 0 & _k_esi = _ep & _v_esi = backlog
    else if backlog eqtype 0 & backlog >= -128 & backlog <= 127
        pp backlog, rsi
        _kv esi, backlog
    else if backlog eqtype 0 & (backlog < 0 | backlog > 0FFFFFFFFh)
        mov rsi, backlog
        _kv esi, backlog
    else if backlog eqtype 0
        mov esi, backlog
        _kv esi, backlog
    else
        mov esi, backlog
    end if
    pp 50, rax
    syscall
}
