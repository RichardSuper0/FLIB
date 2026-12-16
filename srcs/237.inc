macro mbind start, len, mode, nmask, maxnode, flags {
    if start eq rdi
    else if start eq | start eq 0
        xors edi
    else if start in <rregs>
        mov rdi, start
    else if start eqtype 0 & _k_edi = _ep & _v_edi = start
    else if start eqtype 0 & start >= -128 & start <= 127
        pp start, rdi
        _kv edi, start
    else if start eqtype 0 & (start < 0 | start > 0FFFFFFFFh)
        mov rdi, start
        _kv edi, start
    else if start eqtype 0
        mov edi, start
        _kv edi, start
    else
        mov edi, start
    end if
    if len eq rsi
    else if len eq | len eq 0
        xors esi
    else if len in <rregs>
        mov rsi, len
    else if len eqtype 0 & _k_esi = _ep & _v_esi = len
    else if len eqtype 0 & len >= -128 & len <= 127
        pp len, rsi
        _kv esi, len
    else if len eqtype 0 & (len < 0 | len > 0FFFFFFFFh)
        mov rsi, len
        _kv esi, len
    else if len eqtype 0
        mov esi, len
        _kv esi, len
    else
        mov esi, len
    end if
    if mode eq rdx
    else if mode eq | mode eq 0
        xors edx
    else if mode in <rregs>
        mov rdx, mode
    else if mode eqtype 0 & _k_edx = _ep & _v_edx = mode
    else if mode eqtype 0 & mode >= -128 & mode <= 127
        pp mode, rdx
        _kv edx, mode
    else if mode eqtype 0 & (mode < 0 | mode > 0FFFFFFFFh)
        mov rdx, mode
        _kv edx, mode
    else if mode eqtype 0
        mov edx, mode
        _kv edx, mode
    else
        mov edx, mode
    end if
    if nmask eq r10
    else if nmask eq | nmask eq 0
        xors r10d
    else if nmask in <rregs>
        mov r10, nmask
    else if nmask eqtype 0 & _k_r10d = _ep & _v_r10d = nmask
    else if nmask eqtype 0
        mov r10d, nmask
        _kv r10d, nmask
    else
        mov r10d, nmask
    end if
    if maxnode eq r8
    else if maxnode eq | maxnode eq 0
        xors r8d
    else if maxnode in <rregs>
        mov r8, maxnode
    else if maxnode eqtype 0 & _k_r8d = _ep & _v_r8d = maxnode
    else if maxnode eqtype 0 & maxnode >= -128 & maxnode <= 127
        pp maxnode, r8
        _kv r8d, maxnode
    else if maxnode eqtype 0 & (maxnode < 0 | maxnode > 0FFFFFFFFh)
        mov r8, maxnode
        _kv r8d, maxnode
    else if maxnode eqtype 0
        mov r8d, maxnode
        _kv r8d, maxnode
    else
        mov r8d, maxnode
    end if
    if flags eq r9
    else if flags eq | flags eq 0
        xors r9d
    else if flags in <rregs>
        mov r9, flags
    else if flags eqtype 0 & _k_r9d = _ep & _v_r9d = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r9
        _kv r9d, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r9, flags
        _kv r9d, flags
    else if flags eqtype 0
        mov r9d, flags
        _kv r9d, flags
    else
        mov r9d, flags
    end if
    xors eax
    mov al, 237
    syscall
}
