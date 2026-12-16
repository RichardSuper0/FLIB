macro process_vm_writev pid, lvec, liovcnt, rvec, riovcnt, flags {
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
    if lvec eq rsi
    else if lvec eq | lvec eq 0
        xors esi
    else if lvec in <rregs>
        mov rsi, lvec
    else if lvec eqtype 0 & _k_esi = _ep & _v_esi = lvec
    else if lvec eqtype 0
        mov esi, lvec
        _kv esi, lvec
    else
        mov esi, lvec
    end if
    if liovcnt eq rdx
    else if liovcnt eq | liovcnt eq 0
        xors edx
    else if liovcnt in <rregs>
        mov rdx, liovcnt
    else if liovcnt eqtype 0 & _k_edx = _ep & _v_edx = liovcnt
    else if liovcnt eqtype 0 & liovcnt >= -128 & liovcnt <= 127
        pp liovcnt, rdx
        _kv edx, liovcnt
    else if liovcnt eqtype 0 & (liovcnt < 0 | liovcnt > 0FFFFFFFFh)
        mov rdx, liovcnt
        _kv edx, liovcnt
    else if liovcnt eqtype 0
        mov edx, liovcnt
        _kv edx, liovcnt
    else
        mov edx, liovcnt
    end if
    if rvec eq r10
    else if rvec eq | rvec eq 0
        xors r10d
    else if rvec in <rregs>
        mov r10, rvec
    else if rvec eqtype 0 & _k_r10d = _ep & _v_r10d = rvec
    else if rvec eqtype 0
        mov r10d, rvec
        _kv r10d, rvec
    else
        mov r10d, rvec
    end if
    if riovcnt eq r8
    else if riovcnt eq | riovcnt eq 0
        xors r8d
    else if riovcnt in <rregs>
        mov r8, riovcnt
    else if riovcnt eqtype 0 & _k_r8d = _ep & _v_r8d = riovcnt
    else if riovcnt eqtype 0 & riovcnt >= -128 & riovcnt <= 127
        pp riovcnt, r8
        _kv r8d, riovcnt
    else if riovcnt eqtype 0 & (riovcnt < 0 | riovcnt > 0FFFFFFFFh)
        mov r8, riovcnt
        _kv r8d, riovcnt
    else if riovcnt eqtype 0
        mov r8d, riovcnt
        _kv r8d, riovcnt
    else
        mov r8d, riovcnt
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
    mov eax, 311
    syscall
}
