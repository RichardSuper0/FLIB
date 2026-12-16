macro fanotify_mark fanotify_fd, flags, mask_1, mask_2, dfd, pathname {
    if fanotify_fd eq rdi
    else if fanotify_fd eq | fanotify_fd eq 0
        xors edi
    else if fanotify_fd in <rregs>
        mov rdi, fanotify_fd
    else if fanotify_fd eqtype 0 & _k_edi = _ep & _v_edi = fanotify_fd
    else if fanotify_fd eqtype 0 & fanotify_fd >= -128 & fanotify_fd <= 127
        pp fanotify_fd, rdi
        _kv edi, fanotify_fd
    else if fanotify_fd eqtype 0 & (fanotify_fd < 0 | fanotify_fd > 0FFFFFFFFh)
        mov rdi, fanotify_fd
        _kv edi, fanotify_fd
    else if fanotify_fd eqtype 0
        mov edi, fanotify_fd
        _kv edi, fanotify_fd
    else
        mov edi, fanotify_fd
    end if
    if flags eq rsi
    else if flags eq | flags eq 0
        xors esi
    else if flags in <rregs>
        mov rsi, flags
    else if flags eqtype 0 & _k_esi = _ep & _v_esi = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rsi
        _kv esi, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rsi, flags
        _kv esi, flags
    else if flags eqtype 0
        mov esi, flags
        _kv esi, flags
    else
        mov esi, flags
    end if
    if mask_1 eq rdx
    else if mask_1 eq | mask_1 eq 0
        xors edx
    else if mask_1 in <rregs>
        mov rdx, mask_1
    else if mask_1 eqtype 0 & _k_edx = _ep & _v_edx = mask_1
    else if mask_1 eqtype 0 & mask_1 >= -128 & mask_1 <= 127
        pp mask_1, rdx
        _kv edx, mask_1
    else if mask_1 eqtype 0 & (mask_1 < 0 | mask_1 > 0FFFFFFFFh)
        mov rdx, mask_1
        _kv edx, mask_1
    else if mask_1 eqtype 0
        mov edx, mask_1
        _kv edx, mask_1
    else
        mov edx, mask_1
    end if
    if mask_2 eq r10
    else if mask_2 eq | mask_2 eq 0
        xors r10d
    else if mask_2 in <rregs>
        mov r10, mask_2
    else if mask_2 eqtype 0 & _k_r10d = _ep & _v_r10d = mask_2
    else if mask_2 eqtype 0 & mask_2 >= -128 & mask_2 <= 127
        pp mask_2, r10
        _kv r10d, mask_2
    else if mask_2 eqtype 0 & (mask_2 < 0 | mask_2 > 0FFFFFFFFh)
        mov r10, mask_2
        _kv r10d, mask_2
    else if mask_2 eqtype 0
        mov r10d, mask_2
        _kv r10d, mask_2
    else
        mov r10d, mask_2
    end if
    if dfd eq r8
    else if dfd eq | dfd eq 0
        xors r8d
    else if dfd in <rregs>
        mov r8, dfd
    else if dfd eqtype 0 & _k_r8d = _ep & _v_r8d = dfd
    else if dfd eqtype 0 & dfd >= -128 & dfd <= 127
        pp dfd, r8
        _kv r8d, dfd
    else if dfd eqtype 0 & (dfd < 0 | dfd > 0FFFFFFFFh)
        mov r8, dfd
        _kv r8d, dfd
    else if dfd eqtype 0
        mov r8d, dfd
        _kv r8d, dfd
    else
        mov r8d, dfd
    end if
    if pathname eq r9
    else if pathname eq | pathname eq 0
        xors r9d
    else if pathname in <rregs>
        mov r9, pathname
    else if pathname eqtype 0 & _k_r9d = _ep & _v_r9d = pathname
    else if pathname eqtype 0
        mov r9d, pathname
        _kv r9d, pathname
    else
        mov r9d, pathname
    end if
    mov eax, 301
    syscall
}
