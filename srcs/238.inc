macro set_mempolicy mode, nmask, maxnode {
    if mode eq rdi
    else if mode eq | mode eq 0
        xors edi
    else if mode in <rregs>
        mov rdi, mode
    else if mode eqtype 0 & _k_edi = _ep & _v_edi = mode
    else if mode eqtype 0 & mode >= -128 & mode <= 127
        pp mode, rdi
        _kv edi, mode
    else if mode eqtype 0 & (mode < 0 | mode > 0FFFFFFFFh)
        mov rdi, mode
        _kv edi, mode
    else if mode eqtype 0
        mov edi, mode
        _kv edi, mode
    else
        mov edi, mode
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
    xors eax
    mov al, 238
    syscall
}
