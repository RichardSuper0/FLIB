macro epoll_wait epfd, events, maxevents, timeout {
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
    if events eq rsi
    else if events eq | events eq 0
        xors esi
    else if events in <rregs>
        mov rsi, events
    else if events eqtype 0 & _k_esi = _ep & _v_esi = events
    else if events eqtype 0
        mov esi, events
        _kv esi, events
    else
        mov esi, events
    end if
    if maxevents eq rdx
    else if maxevents eq | maxevents eq 0
        xors edx
    else if maxevents in <rregs>
        mov rdx, maxevents
    else if maxevents eqtype 0 & _k_edx = _ep & _v_edx = maxevents
    else if maxevents eqtype 0 & maxevents >= -128 & maxevents <= 127
        pp maxevents, rdx
        _kv edx, maxevents
    else if maxevents eqtype 0 & (maxevents < 0 | maxevents > 0FFFFFFFFh)
        mov rdx, maxevents
        _kv edx, maxevents
    else if maxevents eqtype 0
        mov edx, maxevents
        _kv edx, maxevents
    else
        mov edx, maxevents
    end if
    if timeout eq r10
    else if timeout eq | timeout eq 0
        xors r10d
    else if timeout in <rregs>
        mov r10, timeout
    else if timeout eqtype 0 & _k_r10d = _ep & _v_r10d = timeout
    else if timeout eqtype 0 & timeout >= -128 & timeout <= 127
        pp timeout, r10
        _kv r10d, timeout
    else if timeout eqtype 0 & (timeout < 0 | timeout > 0FFFFFFFFh)
        mov r10, timeout
        _kv r10d, timeout
    else if timeout eqtype 0
        mov r10d, timeout
        _kv r10d, timeout
    else
        mov r10d, timeout
    end if
    xors eax
    mov al, 232
    syscall
}
