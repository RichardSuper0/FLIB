macro socketpair family, type, protocol, sv {
    if family eq rdi
    else if family eq | family eq 0
        xors edi
    else if family in <rregs>
        mov rdi, family
    else if family eqtype 0 & family >= -128 & family <= 127
        pp family, rdi
    else if family eqtype 0 & (family < 0 | family > 0FFFFFFFFh)
        mov rdi, family
    else
        mov edi, family
    end if
    if type eq rsi
    else if type eq | type eq 0
        xors esi
    else if type in <rregs>
        mov rsi, type
    else if type eqtype 0 & type >= -128 & type <= 127
        pp type, rsi
    else if type eqtype 0 & (type < 0 | type > 0FFFFFFFFh)
        mov rsi, type
    else
        mov esi, type
    end if
    if protocol eq rdx
    else if protocol eq | protocol eq 0
        xors edx
    else if protocol in <rregs>
        mov rdx, protocol
    else if protocol eqtype 0 & protocol >= -128 & protocol <= 127
        pp protocol, rdx
    else if protocol eqtype 0 & (protocol < 0 | protocol > 0FFFFFFFFh)
        mov rdx, protocol
    else
        mov edx, protocol
    end if
    if sv eq r10
    else if sv eq | sv eq 0
        xors r10d
    else if sv in <rregs>
        mov r10, sv
    else
        mov r10d, sv
    end if
    pp 53, rax
    syscall
}
