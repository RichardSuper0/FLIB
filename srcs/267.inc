macro readlinkat dfd, path, buf, bufsiz {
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
    if path eq rsi
    else if path eq | path eq 0
        xors esi
    else if path in <rregs>
        mov rsi, path
    else
        mov esi, path
    end if
    if buf eq rdx
    else if buf eq | buf eq 0
        xors edx
    else if buf in <rregs>
        mov rdx, buf
    else
        mov edx, buf
    end if
    if bufsiz eq r10
    else if bufsiz eq | bufsiz eq 0
        xors r10d
    else if bufsiz in <rregs>
        mov r10, bufsiz
    else if bufsiz eqtype 0 & bufsiz >= -128 & bufsiz <= 127
        pp bufsiz, r10
    else if bufsiz eqtype 0 & (bufsiz < 0 | bufsiz > 0FFFFFFFFh)
        mov r10, bufsiz
    else
        mov r10d, bufsiz
    end if
    mov eax, 267
    syscall
}
