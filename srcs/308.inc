macro sys_setns fd, nstype {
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
    if nstype eq rsi
    else if nstype eq | nstype eq 0
        xors esi
    else if nstype in <rregs>
        mov rsi, nstype
    else if nstype eqtype 0 & _k_esi = _ep & _v_esi = nstype
    else if nstype eqtype 0 & nstype >= -128 & nstype <= 127
        pp nstype, rsi
        _kv esi, nstype
    else if nstype eqtype 0 & (nstype < 0 | nstype > 0FFFFFFFFh)
        mov rsi, nstype
        _kv esi, nstype
    else if nstype eqtype 0
        mov esi, nstype
        _kv esi, nstype
    else
        mov esi, nstype
    end if
    mov eax, 308
    syscall
}
