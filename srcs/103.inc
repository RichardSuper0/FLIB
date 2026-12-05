macro syslog type, buf, len {
    if type eq rdi
    else if type eq | type eq 0
        xors edi
    else if type in <rregs>
        mov rdi, type
    else if type eqtype 0 & type >= -128 & type <= 127
        pp type, rdi
    else if type eqtype 0 & (type < 0 | type > 0FFFFFFFFh)
        mov rdi, type
    else
        mov edi, type
    end if
    if buf eq rsi
    else if buf eq | buf eq 0
        xors esi
    else if buf in <rregs>
        mov rsi, buf
    else
        mov esi, buf
    end if
    if len eq rdx
    else if len eq | len eq 0
        xors edx
    else if len in <rregs>
        mov rdx, len
    else if len eqtype 0 & len >= -128 & len <= 127
        pp len, rdx
    else if len eqtype 0 & (len < 0 | len > 0FFFFFFFFh)
        mov rdx, len
    else
        mov edx, len
    end if
    pp 103, rax
    syscall
}
