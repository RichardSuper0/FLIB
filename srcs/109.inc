macro setpgid pid, pgid {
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
    if pgid eq rsi
    else if pgid eq | pgid eq 0
        xors esi
    else if pgid in <rregs>
        mov rsi, pgid
    else if pgid eqtype 0 & pgid >= -128 & pgid <= 127
        pp pgid, rsi
    else if pgid eqtype 0 & (pgid < 0 | pgid > 0FFFFFFFFh)
        mov rsi, pgid
    else
        mov esi, pgid
    end if
    pp 109, rax
    syscall
}
