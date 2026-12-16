macro map_shadow_stack addr, size, flags {
    if addr eq rdi
    else if addr eq | addr eq 0
        xors edi
    else if addr in <rregs>
        mov rdi, addr
    else if addr eqtype 0 & _k_edi = _ep & _v_edi = addr
    else if addr eqtype 0 & addr >= -128 & addr <= 127
        pp addr, rdi
        _kv edi, addr
    else if addr eqtype 0 & (addr < 0 | addr > 0FFFFFFFFh)
        mov rdi, addr
        _kv edi, addr
    else if addr eqtype 0
        mov edi, addr
        _kv edi, addr
    else
        mov edi, addr
    end if
    if size eq rsi
    else if size eq | size eq 0
        xors esi
    else if size in <rregs>
        mov rsi, size
    else if size eqtype 0 & _k_esi = _ep & _v_esi = size
    else if size eqtype 0 & size >= -128 & size <= 127
        pp size, rsi
        _kv esi, size
    else if size eqtype 0 & (size < 0 | size > 0FFFFFFFFh)
        mov rsi, size
        _kv esi, size
    else if size eqtype 0
        mov esi, size
        _kv esi, size
    else
        mov esi, size
    end if
    if flags eq rdx
    else if flags eq | flags eq 0
        xors edx
    else if flags in <rregs>
        mov rdx, flags
    else if flags eqtype 0 & _k_edx = _ep & _v_edx = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rdx
        _kv edx, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rdx, flags
        _kv edx, flags
    else if flags eqtype 0
        mov edx, flags
        _kv edx, flags
    else
        mov edx, flags
    end if
    mov eax, 453
    syscall
}
