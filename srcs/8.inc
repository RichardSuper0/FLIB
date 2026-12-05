macro lseek fd, offset, whence {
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
    if offset eq rsi
    else if offset eq | offset eq 0
        xors esi
    else if offset in <rregs>
        mov rsi, offset
    else if offset eqtype 0 & offset >= -128 & offset <= 127
        pp offset, rsi
    else if offset eqtype 0 & (offset < 0 | offset > 0FFFFFFFFh)
        mov rsi, offset
    else
        mov esi, offset
    end if
    if whence eq rdx
    else if whence eq | whence eq 0
        xors edx
    else if whence in <rregs>
        mov rdx, whence
    else if whence eqtype 0 & whence >= -128 & whence <= 127
        pp whence, rdx
    else if whence eqtype 0 & (whence < 0 | whence > 0FFFFFFFFh)
        mov rdx, whence
    else
        mov edx, whence
    end if
    pp 8, rax
    syscall
}
