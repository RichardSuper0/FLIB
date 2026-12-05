macro getpgid pid {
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
    pp 121, rax
    syscall
}
