macro shmctl shmid, cmd, buf {
    if shmid eq rdi
    else if shmid eq | shmid eq 0
        xors edi
    else if shmid in <rregs>
        mov rdi, shmid
    else if shmid eqtype 0 & shmid >= -128 & shmid <= 127
        pp shmid, rdi
    else if shmid eqtype 0 & (shmid < 0 | shmid > 0FFFFFFFFh)
        mov rdi, shmid
    else
        mov edi, shmid
    end if
    if cmd eq rsi
    else if cmd eq | cmd eq 0
        xors esi
    else if cmd in <rregs>
        mov rsi, cmd
    else if cmd eqtype 0 & cmd >= -128 & cmd <= 127
        pp cmd, rsi
    else if cmd eqtype 0 & (cmd < 0 | cmd > 0FFFFFFFFh)
        mov rsi, cmd
    else
        mov esi, cmd
    end if
    if buf eq rdx
    else if buf eq | buf eq 0
        xors edx
    else if buf in <rregs>
        mov rdx, buf
    else
        mov edx, buf
    end if
    pp 31, rax
    syscall
}
