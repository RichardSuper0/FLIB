macro print fd, b, l, [more] {
    common
        if more eq
            pp 1, rax
            if fd eq 1 | fd eq 2
                pp fd, rdi
            else
                mov edi, fd
            end if
            mov rsi, b
            mov rdx, l
            syscall
        else
            printv fd, b, l, more
        end if
}
