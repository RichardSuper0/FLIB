macro epoll_create size {
    if size eq rdi
    else if size eq | size eq 0
        xors edi
    else if size in <rregs>
        mov rdi, size
    else if size eqtype 0 & _k_edi = _ep & _v_edi = size
    else if size eqtype 0 & size >= -128 & size <= 127
        pp size, rdi
        _kv edi, size
    else if size eqtype 0 & (size < 0 | size > 0FFFFFFFFh)
        mov rdi, size
        _kv edi, size
    else if size eqtype 0
        mov edi, size
        _kv edi, size
    else
        mov edi, size
    end if
    xors eax
    mov al, 213
    syscall
}
