macro umask mask {
    if mask eq rdi
    else if mask eq | mask eq 0
        xors edi
    else if mask in <rregs>
        mov rdi, mask
    else if mask eqtype 0 & mask >= -128 & mask <= 127
        pp mask, rdi
    else if mask eqtype 0 & (mask < 0 | mask > 0FFFFFFFFh)
        mov rdi, mask
    else
        mov edi, mask
    end if
    pp 95, rax
    syscall
}
