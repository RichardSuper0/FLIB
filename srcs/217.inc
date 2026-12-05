macro getdents64 fd, dirent, count {
    if fd eq rdi
    else if fd eq | fd eq 0
        xors edi
    else if fd in <rregs>
        mov rdi, fd
    else if fd eqtype 0 & fd >= -128 & fd <= 127
        pp fd, rdi
    else if fd eqtype 0 & (fd < 0 | fd > 0FFFFFFFFh)
        mov rdi, fd
    else
        mov edi, fd
    end if
    if dirent eq rsi
    else if dirent eq | dirent eq 0
        xors esi
    else if dirent in <rregs>
        mov rsi, dirent
    else
        mov esi, dirent
    end if
    if count eq rdx
    else if count eq | count eq 0
        xors edx
    else if count in <rregs>
        mov rdx, count
    else if count eqtype 0 & count >= -128 & count <= 127
        pp count, rdx
    else if count eqtype 0 & (count < 0 | count > 0FFFFFFFFh)
        mov rdx, count
    else
        mov edx, count
    end if
    mov eax, 217
    syscall
}
