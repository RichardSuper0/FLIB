macro inotify_add_watch fd, path, mask {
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
    if path eq rsi
    else if path eq | path eq 0
        xors esi
    else if path in <rregs>
        mov rsi, path
    else if path eqtype 0 & _k_esi = _ep & _v_esi = path
    else if path eqtype 0
        mov esi, path
        _kv esi, path
    else
        mov esi, path
    end if
    if mask eq rdx
    else if mask eq | mask eq 0
        xors edx
    else if mask in <rregs>
        mov rdx, mask
    else if mask eqtype 0 & _k_edx = _ep & _v_edx = mask
    else if mask eqtype 0 & mask >= -128 & mask <= 127
        pp mask, rdx
        _kv edx, mask
    else if mask eqtype 0 & (mask < 0 | mask > 0FFFFFFFFh)
        mov rdx, mask
        _kv edx, mask
    else if mask eqtype 0
        mov edx, mask
        _kv edx, mask
    else
        mov edx, mask
    end if
    xors eax
    mov al, 254
    syscall
}
