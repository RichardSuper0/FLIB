macro epoll_ctl epfd, op, fd, event {
    if epfd eq rdi
    else if epfd eq | epfd eq 0
        xors edi
    else if epfd in <rregs>
        mov rdi, epfd
    else if epfd eqtype 0 & epfd >= -128 & epfd <= 127
        pp epfd, rdi
    else if epfd eqtype 0 & (epfd < 0 | epfd > 0FFFFFFFFh)
        mov rdi, epfd
    else
        mov edi, epfd
    end if
    if op eq rsi
    else if op eq | op eq 0
        xors esi
    else if op in <rregs>
        mov rsi, op
    else if op eqtype 0 & op >= -128 & op <= 127
        pp op, rsi
    else if op eqtype 0 & (op < 0 | op > 0FFFFFFFFh)
        mov rsi, op
    else
        mov esi, op
    end if
    if fd eq rdx
    else if fd eq | fd eq 0
        xors edx
    else if fd in <rregs>
        mov rdx, fd
    else if fd eqtype 0 & fd >= -128 & fd <= 127
        pp fd, rdx
    else if fd eqtype 0 & (fd < 0 | fd > 0FFFFFFFFh)
        mov rdx, fd
    else
        mov edx, fd
    end if
    if event eq r10
    else if event eq | event eq 0
        xors r10d
    else if event in <rregs>
        mov r10, event
    else
        mov r10d, event
    end if
    mov eax, 233
    syscall
}
