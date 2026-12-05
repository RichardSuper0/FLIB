macro mremap addr, old_len, new_len, flags, new_addr {
    if addr eq rdi
    else if addr eq | addr eq 0
        xors edi
    else if addr in <rregs>
        mov rdi, addr
    else
        mov edi, addr
    end if
    if old_len eq rsi
    else if old_len eq | old_len eq 0
        xors esi
    else if old_len in <rregs>
        mov rsi, old_len
    else if old_len eqtype 0 & old_len >= -128 & old_len <= 127
        pp old_len, rsi
    else if old_len eqtype 0 & (old_len < 0 | old_len > 0FFFFFFFFh)
        mov rsi, old_len
    else
        mov esi, old_len
    end if
    if new_len eq rdx
    else if new_len eq | new_len eq 0
        xors edx
    else if new_len in <rregs>
        mov rdx, new_len
    else if new_len eqtype 0 & new_len >= -128 & new_len <= 127
        pp new_len, rdx
    else if new_len eqtype 0 & (new_len < 0 | new_len > 0FFFFFFFFh)
        mov rdx, new_len
    else
        mov edx, new_len
    end if
    if flags eq r10
    else if flags eq | flags eq 0
        xors r10d
    else if flags in <rregs>
        mov r10, flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r10
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r10, flags
    else
        mov r10d, flags
    end if
    if new_addr eq r8
    else if new_addr eq | new_addr eq 0
        xors r8d
    else if new_addr in <rregs>
        mov r8, new_addr
    else
        mov r8d, new_addr
    end if
    pp 25, rax
    syscall
}
