macro get_mempolicy policy, nmask, maxnode, addr, flags {
    if policy eq rdi
    else if policy eq | policy eq 0
        xors edi
    else if policy in <rregs>
        mov rdi, policy
    else if policy eqtype 0 & _k_edi = _ep & _v_edi = policy
    else if policy eqtype 0
        mov edi, policy
        _kv edi, policy
    else
        mov edi, policy
    end if
    if nmask eq rsi
    else if nmask eq | nmask eq 0
        xors esi
    else if nmask in <rregs>
        mov rsi, nmask
    else if nmask eqtype 0 & _k_esi = _ep & _v_esi = nmask
    else if nmask eqtype 0
        mov esi, nmask
        _kv esi, nmask
    else
        mov esi, nmask
    end if
    if maxnode eq rdx
    else if maxnode eq | maxnode eq 0
        xors edx
    else if maxnode in <rregs>
        mov rdx, maxnode
    else if maxnode eqtype 0 & _k_edx = _ep & _v_edx = maxnode
    else if maxnode eqtype 0 & maxnode >= -128 & maxnode <= 127
        pp maxnode, rdx
        _kv edx, maxnode
    else if maxnode eqtype 0 & (maxnode < 0 | maxnode > 0FFFFFFFFh)
        mov rdx, maxnode
        _kv edx, maxnode
    else if maxnode eqtype 0
        mov edx, maxnode
        _kv edx, maxnode
    else
        mov edx, maxnode
    end if
    if addr eq r10
    else if addr eq | addr eq 0
        xors r10d
    else if addr in <rregs>
        mov r10, addr
    else if addr eqtype 0 & _k_r10d = _ep & _v_r10d = addr
    else if addr eqtype 0 & addr >= -128 & addr <= 127
        pp addr, r10
        _kv r10d, addr
    else if addr eqtype 0 & (addr < 0 | addr > 0FFFFFFFFh)
        mov r10, addr
        _kv r10d, addr
    else if addr eqtype 0
        mov r10d, addr
        _kv r10d, addr
    else
        mov r10d, addr
    end if
    if flags eq r8
    else if flags eq | flags eq 0
        xors r8d
    else if flags in <rregs>
        mov r8, flags
    else if flags eqtype 0 & _k_r8d = _ep & _v_r8d = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r8
        _kv r8d, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r8, flags
        _kv r8d, flags
    else if flags eqtype 0
        mov r8d, flags
        _kv r8d, flags
    else
        mov r8d, flags
    end if
    xors eax
    mov al, 239
    syscall
}
