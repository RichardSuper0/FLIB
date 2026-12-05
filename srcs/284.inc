macro eventfd count {
    if count eq rdi
    else if count eq | count eq 0
        xors edi
    else if count in <rregs>
        mov rdi, count
    else if count eqtype 0 & count >= -128 & count <= 127
        pp count, rdi
    else if count eqtype 0 & (count < 0 | count > 0FFFFFFFFh)
        mov rdi, count
    else
        mov edi, count
    end if
    mov eax, 284
    syscall
}
