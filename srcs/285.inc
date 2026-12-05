macro fallocate fd, mode, offset, len {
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
    if mode eq rsi
    else if mode eq | mode eq 0
        xors esi
    else if mode in <rregs>
        mov rsi, mode
    else if mode eqtype 0 & mode >= -128 & mode <= 127
        pp mode, rsi
    else if mode eqtype 0 & (mode < 0 | mode > 0FFFFFFFFh)
        mov rsi, mode
    else
        mov esi, mode
    end if
    if offset eq rdx
    else if offset eq | offset eq 0
        xors edx
    else if offset in <rregs>
        mov rdx, offset
    else if offset eqtype 0 & offset >= -128 & offset <= 127
        pp offset, rdx
    else if offset eqtype 0 & (offset < 0 | offset > 0FFFFFFFFh)
        mov rdx, offset
    else
        mov edx, offset
    end if
    if len eq r10
    else if len eq | len eq 0
        xors r10d
    else if len in <rregs>
        mov r10, len
    else if len eqtype 0 & len >= -128 & len <= 127
        pp len, r10
    else if len eqtype 0 & (len < 0 | len > 0FFFFFFFFh)
        mov r10, len
    else
        mov r10d, len
    end if
    mov eax, 285
    syscall
}
