macro mlock2 start, len, flags {
    if start eq rdi
    else if start eq | start eq 0
        xors edi
    else if start in <rregs>
        mov rdi, start
    else if start eqtype 0 & _k_edi = _ep & _v_edi = start
    else if start eqtype 0 & start >= -128 & start <= 127
        pp start, rdi
        _kv edi, start
    else if start eqtype 0 & (start < 0 | start > 0FFFFFFFFh)
        mov rdi, start
        _kv edi, start
    else if start eqtype 0
        mov edi, start
        _kv edi, start
    else
        mov edi, start
    end if
    if len eq rsi
    else if len eq | len eq 0
        xors esi
    else if len in <rregs>
        mov rsi, len
    else if len eqtype 0 & _k_esi = _ep & _v_esi = len
    else if len eqtype 0 & len >= -128 & len <= 127
        pp len, rsi
        _kv esi, len
    else if len eqtype 0 & (len < 0 | len > 0FFFFFFFFh)
        mov rsi, len
        _kv esi, len
    else if len eqtype 0
        mov esi, len
        _kv esi, len
    else
        mov esi, len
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
    mov eax, 325
    syscall
}
