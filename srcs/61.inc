macro wait4 pid, stat_addr, options, ru {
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
    if stat_addr eq rsi
    else if stat_addr eq | stat_addr eq 0
        xors esi
    else if stat_addr in <rregs>
        mov rsi, stat_addr
    else if stat_addr eqtype 0 & _k_esi = _ep & _v_esi = stat_addr
    else if stat_addr eqtype 0
        mov esi, stat_addr
        _kv esi, stat_addr
    else
        mov esi, stat_addr
    end if
    if options eq rdx
    else if options eq | options eq 0
        xors edx
    else if options in <rregs>
        mov rdx, options
    else if options eqtype 0 & _k_edx = _ep & _v_edx = options
    else if options eqtype 0 & options >= -128 & options <= 127
        pp options, rdx
        _kv edx, options
    else if options eqtype 0 & (options < 0 | options > 0FFFFFFFFh)
        mov rdx, options
        _kv edx, options
    else if options eqtype 0
        mov edx, options
        _kv edx, options
    else
        mov edx, options
    end if
    if ru eq r10
    else if ru eq | ru eq 0
        xors r10d
    else if ru in <rregs>
        mov r10, ru
    else if ru eqtype 0 & _k_r10d = _ep & _v_r10d = ru
    else if ru eqtype 0
        mov r10d, ru
        _kv r10d, ru
    else
        mov r10d, ru
    end if
    pp 61, rax
    syscall
}
