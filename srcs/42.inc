macro connect fd, addr, addrlen {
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
    if addr eq rsi
    else if addr eq | addr eq 0
        xors esi
    else if addr in <rregs>
        mov rsi, addr
    else
        mov esi, addr
    end if
    if addrlen eq rdx
    else if addrlen eq | addrlen eq 0
        xors edx
    else if addrlen in <rregs>
        mov rdx, addrlen
    else if addrlen eqtype 0 & addrlen >= -128 & addrlen <= 127
        pp addrlen, rdx
    else if addrlen eqtype 0 & (addrlen < 0 | addrlen > 0FFFFFFFFh)
        mov rdx, addrlen
    else
        mov edx, addrlen
    end if
    pp 42, rax
    syscall
}
