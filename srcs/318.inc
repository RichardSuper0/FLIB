macro getrandom buf, count, flags {
    if buf eq rdi
    else if buf eq | buf eq 0
        xors edi
    else if buf in <rregs>
        mov rdi, buf
    else if buf eqtype 0 & _k_edi = _ep & _v_edi = buf
    else if buf eqtype 0
        mov edi, buf
        _kv edi, buf
    else
        mov edi, buf
    end if
    if count eq rsi
    else if count eq | count eq 0
        xors esi
    else if count in <rregs>
        mov rsi, count
    else if count eqtype 0 & _k_esi = _ep & _v_esi = count
    else if count eqtype 0 & count >= -128 & count <= 127
        pp count, rsi
        _kv esi, count
    else if count eqtype 0 & (count < 0 | count > 0FFFFFFFFh)
        mov rsi, count
        _kv esi, count
    else if count eqtype 0
        mov esi, count
        _kv esi, count
    else
        mov esi, count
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
    mov eax, 318
    syscall
}
