macro alarm seconds {
    if seconds eq rdi
    else if seconds eq | seconds eq 0
        xors edi
    else if seconds in <rregs>
        mov rdi, seconds
    else if seconds eqtype 0 & seconds >= -128 & seconds <= 127
        pp seconds, rdi
    else if seconds eqtype 0 & (seconds < 0 | seconds > 0FFFFFFFFh)
        mov rdi, seconds
    else
        mov edi, seconds
    end if
    pp 37, rax
    syscall
}
