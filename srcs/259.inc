macro mknodat dfd, filename, mode, dev {
    if dfd eq rdi
    else if dfd eq | dfd eq 0
        xors edi
    else if dfd in <rregs>
        mov rdi, dfd
    else if dfd eqtype 0 & _k_edi = _ep & _v_edi = dfd
    else if dfd eqtype 0 & dfd >= -128 & dfd <= 127
        pp dfd, rdi
        _kv edi, dfd
    else if dfd eqtype 0 & (dfd < 0 | dfd > 0FFFFFFFFh)
        mov rdi, dfd
        _kv edi, dfd
    else if dfd eqtype 0
        mov edi, dfd
        _kv edi, dfd
    else
        mov edi, dfd
    end if
    if filename eq rsi
    else if filename eq | filename eq 0
        xors esi
    else if filename in <rregs>
        mov rsi, filename
    else if filename eqtype 0 & _k_esi = _ep & _v_esi = filename
    else if filename eqtype 0
        mov esi, filename
        _kv esi, filename
    else
        mov esi, filename
    end if
    if mode eq rdx
    else if mode eq | mode eq 0
        xors edx
    else if mode in <rregs>
        mov rdx, mode
    else if mode eqtype 0 & _k_edx = _ep & _v_edx = mode
    else if mode eqtype 0 & mode >= -128 & mode <= 127
        pp mode, rdx
        _kv edx, mode
    else if mode eqtype 0 & (mode < 0 | mode > 0FFFFFFFFh)
        mov rdx, mode
        _kv edx, mode
    else if mode eqtype 0
        mov edx, mode
        _kv edx, mode
    else
        mov edx, mode
    end if
    if dev eq r10
    else if dev eq | dev eq 0
        xors r10d
    else if dev in <rregs>
        mov r10, dev
    else if dev eqtype 0 & _k_r10d = _ep & _v_r10d = dev
    else if dev eqtype 0 & dev >= -128 & dev <= 127
        pp dev, r10
        _kv r10d, dev
    else if dev eqtype 0 & (dev < 0 | dev > 0FFFFFFFFh)
        mov r10, dev
        _kv r10d, dev
    else if dev eqtype 0
        mov r10d, dev
        _kv r10d, dev
    else
        mov r10d, dev
    end if
    mov eax, 259
    syscall
}
