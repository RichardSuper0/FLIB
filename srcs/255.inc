macro inotify_rm_watch fd, wd {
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
    if wd eq rsi
    else if wd eq | wd eq 0
        xors esi
    else if wd in <rregs>
        mov rsi, wd
    else if wd eqtype 0 & _k_esi = _ep & _v_esi = wd
    else if wd eqtype 0 & wd >= -128 & wd <= 127
        pp wd, rsi
        _kv esi, wd
    else if wd eqtype 0 & (wd < 0 | wd > 0FFFFFFFFh)
        mov rsi, wd
        _kv esi, wd
    else if wd eqtype 0
        mov esi, wd
        _kv esi, wd
    else
        mov esi, wd
    end if
    xors eax
    mov al, 255
    syscall
}
