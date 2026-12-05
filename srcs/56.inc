macro clone flags, stack, ptid, ctid, tls {
    if flags eq rdi
    else if flags eq | flags eq 0
        xors edi
    else if flags in <rregs>
        mov rdi, flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rdi
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rdi, flags
    else
        mov edi, flags
    end if
    if stack eq rsi
    else if stack eq | stack eq 0
        xors esi
    else if stack in <rregs>
        mov rsi, stack
    else
        mov esi, stack
    end if
    if ptid eq rdx
    else if ptid eq | ptid eq 0
        xors edx
    else if ptid in <rregs>
        mov rdx, ptid
    else
        mov edx, ptid
    end if
    if ctid eq r10
    else if ctid eq | ctid eq 0
        xors r10d
    else if ctid in <rregs>
        mov r10, ctid
    else
        mov r10d, ctid
    end if
    if tls eq r8
    else if tls eq | tls eq 0
        xors r8d
    else if tls in <rregs>
        mov r8, tls
    else if tls eqtype 0 & tls >= -128 & tls <= 127
        pp tls, r8
    else if tls eqtype 0 & (tls < 0 | tls > 0FFFFFFFFh)
        mov r8, tls
    else
        mov r8d, tls
    end if
    pp 56, rax
    syscall
}
