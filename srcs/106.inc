macro setgid gid {
    if gid eq rdi
    else if gid eq | gid eq 0
        xors edi
    else if gid in <rregs>
        mov rdi, gid
    else if gid eqtype 0 & gid >= -128 & gid <= 127
        pp gid, rdi
    else if gid eqtype 0 & (gid < 0 | gid > 0FFFFFFFFh)
        mov rdi, gid
    else
        mov edi, gid
    end if
    pp 106, rax
    syscall
}
