macro rename old, new {
    if old eq rdi
    else if old eq | old eq 0
        xors edi
    else if old in <rregs>
        mov rdi, old
    else
        mov edi, old
    end if
    if new eq rsi
    else if new eq | new eq 0
        xors esi
    else if new in <rregs>
        mov rsi, new
    else
        mov esi, new
    end if
    pp 82, rax
    syscall
}
