macro epoll_ctl epfd, op, fd, event {
    if epfd eq rdi
    else if epfd eq | epfd eq 0
        xors edi
    else if epfd in <rregs>
        mov rdi, epfd
    else if epfd eqtype 0 & _k_edi = _ep & _v_edi = epfd
    else if epfd eqtype 0 & epfd >= -128 & epfd <= 127
        pp epfd, rdi
        _kv edi, epfd
    else if epfd eqtype 0 & (epfd < 0 | epfd > 0FFFFFFFFh)
        mov rdi, epfd
        _kv edi, epfd
    else if epfd eqtype 0
        mov edi, epfd
        _kv edi, epfd
    else
        mov edi, epfd
    end if
    if op eq rsi
    else if op eq | op eq 0
        xors esi
    else if op in <rregs>
        mov rsi, op
    else if op eqtype 0 & _k_esi = _ep & _v_esi = op
    else if op eqtype 0 & op >= -128 & op <= 127
        pp op, rsi
        _kv esi, op
    else if op eqtype 0 & (op < 0 | op > 0FFFFFFFFh)
        mov rsi, op
        _kv esi, op
    else if op eqtype 0
        mov esi, op
        _kv esi, op
    else
        mov esi, op
    end if
    if fd eq rdx
    else if fd eq | fd eq 0
        xors edx
    else if fd in <rregs>
        mov rdx, fd
    else if fd eqtype 0 & _k_edx = _ep & _v_edx = fd
    else if fd eqtype 0 & fd >= -128 & fd <= 127
        pp fd, rdx
        _kv edx, fd
    else if fd eqtype 0 & (fd < 0 | fd > 0FFFFFFFFh)
        mov rdx, fd
        _kv edx, fd
    else if fd eqtype 0
        mov edx, fd
        _kv edx, fd
    else
        mov edx, fd
    end if
    if event eq r10
    else if event eq | event eq 0
        xors r10d
    else if event in <rregs>
        mov r10, event
    else if event eqtype 0 & _k_r10d = _ep & _v_r10d = event
    else if event eqtype 0
        mov r10d, event
        _kv r10d, event
    else
        mov r10d, event
    end if
    xors eax
    mov al, 233
    syscall
}
