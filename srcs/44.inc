macro sendto fd, buf, len, flags, addr, addrlen {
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
    if buf eq rsi
    else if buf eq | buf eq 0
        xors esi
    else if buf in <rregs>
        mov rsi, buf
    else
        mov esi, buf
    end if
    if len eq rdx
    else if len eq | len eq 0
        xors edx
    else if len in <rregs>
        mov rdx, len
    else if len eqtype 0 & len >= -128 & len <= 127
        pp len, rdx
    else if len eqtype 0 & (len < 0 | len > 0FFFFFFFFh)
        mov rdx, len
    else
        mov edx, len
    end if
    if flags eq r10
    else if flags eq | flags eq 0
        xors r10d
    else if flags in <rregs>
        mov r10, flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r10
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r10, flags
    else
        mov r10d, flags
    end if
    if addr eq r8
    else if addr eq | addr eq 0
        xors r8d
    else if addr in <rregs>
        mov r8, addr
    else
        mov r8d, addr
    end if
    if addrlen eq r9
    else if addrlen eq | addrlen eq 0
        xors r9d
    else if addrlen in <rregs>
        mov r9, addrlen
    else if addrlen eqtype 0 & addrlen >= -128 & addrlen <= 127
        pp addrlen, r9
    else if addrlen eqtype 0 & (addrlen < 0 | addrlen > 0FFFFFFFFh)
        mov r9, addrlen
    else
        mov r9d, addrlen
    end if
    pp 44, rax
    syscall
}
