macro gettimeofday tv, tz {
    if tv eq rdi
    else if tv eq | tv eq 0
        xors edi
    else if tv in <rregs>
        mov rdi, tv
    else
        mov edi, tv
    end if
    if tz eq rsi
    else if tz eq | tz eq 0
        xors esi
    else if tz in <rregs>
        mov rsi, tz
    else
        mov esi, tz
    end if
    pp 96, rax
    syscall
}
