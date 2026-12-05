macro setuid uid {
    if uid eq rdi
    else if uid eq | uid eq 0
        xors edi
    else if uid in <rregs>
        mov rdi, uid
    else if uid eqtype 0 & uid >= -128 & uid <= 127
        pp uid, rdi
    else if uid eqtype 0 & (uid < 0 | uid > 0FFFFFFFFh)
        mov rdi, uid
    else
        mov edi, uid
    end if
    pp 105, rax
    syscall
}
