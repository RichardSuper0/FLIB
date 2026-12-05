macro epoll_create size {
    if size eq rdi
    else if size eq | size eq 0
        xors edi
    else if size in <rregs>
        mov rdi, size
    else if size eqtype 0 & size >= -128 & size <= 127
        pp size, rdi
    else if size eqtype 0 & (size < 0 | size > 0FFFFFFFFh)
        mov rdi, size
    else
        mov edi, size
    end if
    mov eax, 213
    syscall
}
