macro wait4 pid, stat_addr, options, ru {
    if pid eq rdi
    else if pid eq | pid eq 0
        xors edi
    else if pid in <rregs>
        mov rdi, pid
    else if pid eqtype 0 & pid >= -128 & pid <= 127
        pp pid, rdi
    else if pid eqtype 0 & (pid < 0 | pid > 0FFFFFFFFh)
        mov rdi, pid
    else
        mov edi, pid
    end if
    if stat_addr eq rsi
    else if stat_addr eq | stat_addr eq 0
        xors esi
    else if stat_addr in <rregs>
        mov rsi, stat_addr
    else
        mov esi, stat_addr
    end if
    if options eq rdx
    else if options eq | options eq 0
        xors edx
    else if options in <rregs>
        mov rdx, options
    else if options eqtype 0 & options >= -128 & options <= 127
        pp options, rdx
    else if options eqtype 0 & (options < 0 | options > 0FFFFFFFFh)
        mov rdx, options
    else
        mov edx, options
    end if
    if ru eq r10
    else if ru eq | ru eq 0
        xors r10d
    else if ru in <rregs>
        mov r10, ru
    else
        mov r10d, ru
    end if
    pp 61, rax
    syscall
}
