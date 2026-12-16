macro arch_prctl code, addr {
    if code eq rdi
    else if code eq | code eq 0
        xors edi
    else if code in <rregs>
        mov rdi, code
    else if code eqtype 0 & _k_edi = _ep & _v_edi = code
    else if code eqtype 0 & code >= -128 & code <= 127
        pp code, rdi
        _kv edi, code
    else if code eqtype 0 & (code < 0 | code > 0FFFFFFFFh)
        mov rdi, code
        _kv edi, code
    else if code eqtype 0
        mov edi, code
        _kv edi, code
    else
        mov edi, code
    end if
    if addr eq rsi
    else if addr eq | addr eq 0
        xors esi
    else if addr in <rregs>
        mov rsi, addr
    else if addr eqtype 0 & _k_esi = _ep & _v_esi = addr
    else if addr eqtype 0 & addr >= -128 & addr <= 127
        pp addr, rsi
        _kv esi, addr
    else if addr eqtype 0 & (addr < 0 | addr > 0FFFFFFFFh)
        mov rsi, addr
        _kv esi, addr
    else if addr eqtype 0
        mov esi, addr
        _kv esi, addr
    else
        mov esi, addr
    end if
    xors eax
    mov al, 158
    syscall
}
