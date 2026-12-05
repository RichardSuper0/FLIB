macro newfstatat dfd, file, buf, flag {
    if dfd eq rdi
    else if dfd eq | dfd eq 0
        xors edi
    else if dfd in <rregs>
        mov rdi, dfd
    else if dfd eqtype 0 & dfd >= -128 & dfd <= 127
        pp dfd, rdi
    else if dfd eqtype 0 & (dfd < 0 | dfd > 0FFFFFFFFh)
        mov rdi, dfd
    else
        mov edi, dfd
    end if
    if file eq rsi
    else if file eq | file eq 0
        xors esi
    else if file in <rregs>
        mov rsi, file
    else
        mov esi, file
    end if
    if buf eq rdx
    else if buf eq | buf eq 0
        xors edx
    else if buf in <rregs>
        mov rdx, buf
    else
        mov edx, buf
    end if
    if flag eq r10
    else if flag eq | flag eq 0
        xors r10d
    else if flag in <rregs>
        mov r10, flag
    else if flag eqtype 0 & flag >= -128 & flag <= 127
        pp flag, r10
    else if flag eqtype 0 & (flag < 0 | flag > 0FFFFFFFFh)
        mov r10, flag
    else
        mov r10d, flag
    end if
    mov eax, 262
    syscall
}
