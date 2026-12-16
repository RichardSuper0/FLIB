macro flistxattr fd, lst, size {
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
    if lst eq rsi
    else if lst eq | lst eq 0
        xors esi
    else if lst in <rregs>
        mov rsi, lst
    else if lst eqtype 0 & _k_esi = _ep & _v_esi = lst
    else if lst eqtype 0
        mov esi, lst
        _kv esi, lst
    else
        mov esi, lst
    end if
    if size eq rdx
    else if size eq | size eq 0
        xors edx
    else if size in <rregs>
        mov rdx, size
    else if size eqtype 0 & _k_edx = _ep & _v_edx = size
    else if size eqtype 0 & size >= -128 & size <= 127
        pp size, rdx
        _kv edx, size
    else if size eqtype 0 & (size < 0 | size > 0FFFFFFFFh)
        mov rdx, size
        _kv edx, size
    else if size eqtype 0
        mov edx, size
        _kv edx, size
    else
        mov edx, size
    end if
    xors eax
    mov al, 196
    syscall
}
