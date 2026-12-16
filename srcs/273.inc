macro set_robust_list head, len {
    if head eq rdi
    else if head eq | head eq 0
        xors edi
    else if head in <rregs>
        mov rdi, head
    else if head eqtype 0 & _k_edi = _ep & _v_edi = head
    else if head eqtype 0
        mov edi, head
        _kv edi, head
    else
        mov edi, head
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
    mov eax, 273
    syscall
}
