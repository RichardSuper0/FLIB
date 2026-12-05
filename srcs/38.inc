macro setitimer which, value, ovalue {
    if which eq rdi
    else if which eq | which eq 0
        xors edi
    else if which in <rregs>
        mov rdi, which
    else if which eqtype 0 & which >= -128 & which <= 127
        pp which, rdi
    else if which eqtype 0 & (which < 0 | which > 0FFFFFFFFh)
        mov rdi, which
    else
        mov edi, which
    end if
    if value eq rsi
    else if value eq | value eq 0
        xors esi
    else if value in <rregs>
        mov rsi, value
    else
        mov esi, value
    end if
    if ovalue eq rdx
    else if ovalue eq | ovalue eq 0
        xors edx
    else if ovalue in <rregs>
        mov rdx, ovalue
    else
        mov edx, ovalue
    end if
    pp 38, rax
    syscall
}
