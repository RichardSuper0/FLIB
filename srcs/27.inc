macro mincore addr, length, vec {
    if addr eq rdi
    else if addr eq | addr eq 0
        xors edi
    else if addr in <rregs>
        mov rdi, addr
    else
        mov edi, addr
    end if
    if length eq rsi
    else if length eq | length eq 0
        xors esi
    else if length in <rregs>
        mov rsi, length
    else if length eqtype 0 & length >= -128 & length <= 127
        pp length, rsi
    else if length eqtype 0 & (length < 0 | length > 0FFFFFFFFh)
        mov rsi, length
    else
        mov esi, length
    end if
    if vec eq rdx
    else if vec eq | vec eq 0
        xors edx
    else if vec in <rregs>
        mov rdx, vec
    else
        mov edx, vec
    end if
    pp 27, rax
    syscall
}
