macro stat file, buf {
    if file in <rregs>
        mov rdi, file
    else
        mov edi, file
    end if
    if buf in <rregs>
        mov rsi, buf
    else
        mov esi, buf
    end if
    pp 4, rax
    syscall
}
