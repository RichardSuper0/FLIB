macro futex uaddr, op, val, utime, uaddr2, val3 {
    if uaddr eq rdi
    else if uaddr eq | uaddr eq 0
        xors edi
    else if uaddr in <rregs>
        mov rdi, uaddr
    else
        mov edi, uaddr
    end if
    if op eq rsi
    else if op eq | op eq 0
        xors esi
    else if op in <rregs>
        mov rsi, op
    else if op eqtype 0 & op >= -128 & op <= 127
        pp op, rsi
    else if op eqtype 0 & (op < 0 | op > 0FFFFFFFFh)
        mov rsi, op
    else
        mov esi, op
    end if
    if val eq rdx
    else if val eq | val eq 0
        xors edx
    else if val in <rregs>
        mov rdx, val
    else if val eqtype 0 & val >= -128 & val <= 127
        pp val, rdx
    else if val eqtype 0 & (val < 0 | val > 0FFFFFFFFh)
        mov rdx, val
    else
        mov edx, val
    end if
    if utime eq r10
    else if utime eq | utime eq 0
        xors r10d
    else if utime in <rregs>
        mov r10, utime
    else
        mov r10d, utime
    end if
    if uaddr2 eq r8
    else if uaddr2 eq | uaddr2 eq 0
        xors r8d
    else if uaddr2 in <rregs>
        mov r8, uaddr2
    else
        mov r8d, uaddr2
    end if
    if val3 eq r9
    else if val3 eq | val3 eq 0
        xors r9d
    else if val3 in <rregs>
        mov r9, val3
    else if val3 eqtype 0 & val3 >= -128 & val3 <= 127
        pp val3, r9
    else if val3 eqtype 0 & (val3 < 0 | val3 > 0FFFFFFFFh)
        mov r9, val3
    else
        mov r9d, val3
    end if
    mov eax, 202
    syscall
}
