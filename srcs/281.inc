macro epoll_pwait epfd, events, maxevents, timeout, sigmask, sigsetsize {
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
    if events eq rsi
    else if events eq | events eq 0
        xors esi
    else if events in <rregs>
        mov rsi, events
    else
        mov esi, events
    end if
    if maxevents eq rdx
    else if maxevents eq | maxevents eq 0
        xors edx
    else if maxevents in <rregs>
        mov rdx, maxevents
    else if maxevents eqtype 0 & maxevents >= -128 & maxevents <= 127
        pp maxevents, rdx
    else if maxevents eqtype 0 & (maxevents < 0 | maxevents > 0FFFFFFFFh)
        mov rdx, maxevents
    else
        mov edx, maxevents
    end if
    if timeout eq r10
    else if timeout eq | timeout eq 0
        xors r10d
    else if timeout in <rregs>
        mov r10, timeout
    else if timeout eqtype 0 & timeout >= -128 & timeout <= 127
        pp timeout, r10
    else if timeout eqtype 0 & (timeout < 0 | timeout > 0FFFFFFFFh)
        mov r10, timeout
    else
        mov r10d, timeout
    end if
    if sigmask eq r8
    else if sigmask eq | sigmask eq 0
        xors r8d
    else if sigmask in <rregs>
        mov r8, sigmask
    else
        mov r8d, sigmask
    end if
    if sigsetsize eq r9
    else if sigsetsize eq | sigsetsize eq 0
        xors r9d
    else if sigsetsize in <rregs>
        mov r9, sigsetsize
    else if sigsetsize eqtype 0 & sigsetsize >= -128 & sigsetsize <= 127
        pp sigsetsize, r9
    else if sigsetsize eqtype 0 & (sigsetsize < 0 | sigsetsize > 0FFFFFFFFh)
        mov r9, sigsetsize
    else
        mov r9d, sigsetsize
    end if
    mov eax, 281
    syscall
}
