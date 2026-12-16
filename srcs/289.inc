macro signalfd4 ufd, user_mask, sizemask, flags {
    if ufd eq rdi
    else if ufd eq | ufd eq 0
        xors edi
    else if ufd in <rregs>
        mov rdi, ufd
    else if ufd eqtype 0 & _k_edi = _ep & _v_edi = ufd
    else if ufd eqtype 0 & ufd >= -128 & ufd <= 127
        pp ufd, rdi
        _kv edi, ufd
    else if ufd eqtype 0 & (ufd < 0 | ufd > 0FFFFFFFFh)
        mov rdi, ufd
        _kv edi, ufd
    else if ufd eqtype 0
        mov edi, ufd
        _kv edi, ufd
    else
        mov edi, ufd
    end if
    if user_mask eq rsi
    else if user_mask eq | user_mask eq 0
        xors esi
    else if user_mask in <rregs>
        mov rsi, user_mask
    else if user_mask eqtype 0 & _k_esi = _ep & _v_esi = user_mask
    else if user_mask eqtype 0
        mov esi, user_mask
        _kv esi, user_mask
    else
        mov esi, user_mask
    end if
    if sizemask eq rdx
    else if sizemask eq | sizemask eq 0
        xors edx
    else if sizemask in <rregs>
        mov rdx, sizemask
    else if sizemask eqtype 0 & _k_edx = _ep & _v_edx = sizemask
    else if sizemask eqtype 0 & sizemask >= -128 & sizemask <= 127
        pp sizemask, rdx
        _kv edx, sizemask
    else if sizemask eqtype 0 & (sizemask < 0 | sizemask > 0FFFFFFFFh)
        mov rdx, sizemask
        _kv edx, sizemask
    else if sizemask eqtype 0
        mov edx, sizemask
        _kv edx, sizemask
    else
        mov edx, sizemask
    end if
    if flags eq r10
    else if flags eq | flags eq 0
        xors r10d
    else if flags in <rregs>
        mov r10, flags
    else if flags eqtype 0 & _k_r10d = _ep & _v_r10d = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r10
        _kv r10d, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r10, flags
        _kv r10d, flags
    else if flags eqtype 0
        mov r10d, flags
        _kv r10d, flags
    else
        mov r10d, flags
    end if
    mov eax, 289
    syscall
}
