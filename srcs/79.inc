macro getcwd buf, size {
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
    pp 79, rax
    syscall
}
