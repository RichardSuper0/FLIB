macro unlinkat dfd, path, flag {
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
    if flag eq rdx
    else if flag eq | flag eq 0
        xors edx
    else if flag in <rregs>
        mov rdx, flag
    else if flag eqtype 0 & flag >= -128 & flag <= 127
        pp flag, rdx
    else if flag eqtype 0 & (flag < 0 | flag > 0FFFFFFFFh)
        mov rdx, flag
    else
        mov edx, flag
    end if
    mov eax, 263
    syscall
}
