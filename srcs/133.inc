macro mknod filename, mode, dev {
    if filename eq rdi
    else if filename eq | filename eq 0
        xors edi
    else if filename in <rregs>
        mov rdi, filename
    else if filename eqtype 0 & _k_edi = _ep & _v_edi = filename
    else if filename eqtype 0
        mov edi, filename
        _kv edi, filename
    else
        mov edi, filename
    end if
    if mode eq rsi
    else if mode eq | mode eq 0
        xors esi
    else if mode in <rregs>
        mov rsi, mode
    else if mode eqtype 0 & _k_esi = _ep & _v_esi = mode
    else if mode eqtype 0 & mode >= -128 & mode <= 127
        pp mode, rsi
        _kv esi, mode
    else if mode eqtype 0 & (mode < 0 | mode > 0FFFFFFFFh)
        mov rsi, mode
        _kv esi, mode
    else if mode eqtype 0
        mov esi, mode
        _kv esi, mode
    else
        mov esi, mode
    end if
    if dev eq rdx
    else if dev eq | dev eq 0
        xors edx
    else if dev in <rregs>
        mov rdx, dev
    else if dev eqtype 0 & _k_edx = _ep & _v_edx = dev
    else if dev eqtype 0 & dev >= -128 & dev <= 127
        pp dev, rdx
        _kv edx, dev
    else if dev eqtype 0 & (dev < 0 | dev > 0FFFFFFFFh)
        mov rdx, dev
        _kv edx, dev
    else if dev eqtype 0
        mov edx, dev
        _kv edx, dev
    else
        mov edx, dev
    end if
    xors eax
    mov al, 133
    syscall
}
