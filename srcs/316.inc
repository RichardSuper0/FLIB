macro renameat2 olddfd, oldname, newdfd, newname, flags {
    if olddfd eq rdi
    else if olddfd eq | olddfd eq 0
        xors edi
    else if olddfd in <rregs>
        mov rdi, olddfd
    else if olddfd eqtype 0 & olddfd >= -128 & olddfd <= 127
        pp olddfd, rdi
    else if olddfd eqtype 0 & (olddfd < 0 | olddfd > 0FFFFFFFFh)
        mov rdi, olddfd
    else
        mov edi, olddfd
    end if
    if oldname eq rsi
    else if oldname eq | oldname eq 0
        xors esi
    else if oldname in <rregs>
        mov rsi, oldname
    else
        mov esi, oldname
    end if
    if newdfd eq rdx
    else if newdfd eq | newdfd eq 0
        xors edx
    else if newdfd in <rregs>
        mov rdx, newdfd
    else if newdfd eqtype 0 & newdfd >= -128 & newdfd <= 127
        pp newdfd, rdx
    else if newdfd eqtype 0 & (newdfd < 0 | newdfd > 0FFFFFFFFh)
        mov rdx, newdfd
    else
        mov edx, newdfd
    end if
    if newname eq r10
    else if newname eq | newname eq 0
        xors r10d
    else if newname in <rregs>
        mov r10, newname
    else
        mov r10d, newname
    end if
    if flags eq r8
    else if flags eq | flags eq 0
        xors r8d
    else if flags in <rregs>
        mov r8, flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r8
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r8, flags
    else
        mov r8d, flags
    end if
    mov eax, 316
    syscall
}
