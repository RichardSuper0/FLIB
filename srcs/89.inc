macro readlink path, buf, bufsiz {
    if path eq rdi
    else if path eq | path eq 0
        xors edi
    else if path in <rregs>
        mov rdi, path
    else
        mov edi, path
    end if
    if buf eq rsi
    else if buf eq | buf eq 0
        xors esi
    else if buf in <rregs>
        mov rsi, buf
    else
        mov esi, buf
    end if
    if bufsiz eq rdx
    else if bufsiz eq | bufsiz eq 0
        xors edx
    else if bufsiz in <rregs>
        mov rdx, bufsiz
    else if bufsiz eqtype 0 & bufsiz >= -128 & bufsiz <= 127
        pp bufsiz, rdx
    else if bufsiz eqtype 0 & (bufsiz < 0 | bufsiz > 0FFFFFFFFh)
        mov rdx, bufsiz
    else
        mov edx, bufsiz
    end if
    pp 89, rax
    syscall
}
