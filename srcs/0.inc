macro read fd, b, l, [more] {
    common
        if more eq
            xor eax, eax
            mov edi, fd
            mov rsi, b
            mov rdx, l
            syscall
        else
            readv fd, b, l, more
        end if
}
