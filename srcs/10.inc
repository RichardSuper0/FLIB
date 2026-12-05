macro mprotect addr, length, prot {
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
    if prot eq rdx
    else if prot eq | prot eq 0
        xors edx
    else if prot in <rregs>
        mov rdx, prot
    else if prot eqtype 0 & prot >= -128 & prot <= 127
        pp prot, rdx
    else if prot eqtype 0 & (prot < 0 | prot > 0FFFFFFFFh)
        mov rdx, prot
    else
        mov edx, prot
    end if
    pp 10, rax
    syscall
}
