macro migrate_pages pid, maxnode, frm, dst {
    if pid eq rdi
    else if pid eq | pid eq 0
        xors edi
    else if pid in <rregs>
        mov rdi, pid
    else if pid eqtype 0 & _k_edi = _ep & _v_edi = pid
    else if pid eqtype 0 & pid >= -128 & pid <= 127
        pp pid, rdi
        _kv edi, pid
    else if pid eqtype 0 & (pid < 0 | pid > 0FFFFFFFFh)
        mov rdi, pid
        _kv edi, pid
    else if pid eqtype 0
        mov edi, pid
        _kv edi, pid
    else
        mov edi, pid
    end if
    if maxnode eq rsi
    else if maxnode eq | maxnode eq 0
        xors esi
    else if maxnode in <rregs>
        mov rsi, maxnode
    else if maxnode eqtype 0 & _k_esi = _ep & _v_esi = maxnode
    else if maxnode eqtype 0 & maxnode >= -128 & maxnode <= 127
        pp maxnode, rsi
        _kv esi, maxnode
    else if maxnode eqtype 0 & (maxnode < 0 | maxnode > 0FFFFFFFFh)
        mov rsi, maxnode
        _kv esi, maxnode
    else if maxnode eqtype 0
        mov esi, maxnode
        _kv esi, maxnode
    else
        mov esi, maxnode
    end if
    if frm eq rdx
    else if frm eq | frm eq 0
        xors edx
    else if frm in <rregs>
        mov rdx, frm
    else if frm eqtype 0 & _k_edx = _ep & _v_edx = frm
    else if frm eqtype 0
        mov edx, frm
        _kv edx, frm
    else
        mov edx, frm
    end if
    if dst eq r10
    else if dst eq | dst eq 0
        xors r10d
    else if dst in <rregs>
        mov r10, dst
    else if dst eqtype 0 & _k_r10d = _ep & _v_r10d = dst
    else if dst eqtype 0
        mov r10d, dst
        _kv r10d, dst
    else
        mov r10d, dst
    end if
    mov eax, 256
    syscall
}
