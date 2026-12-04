macro print fd, b, l, [more] {
    common
        if more eq
            mov eax, 1
            mov edi, fd
            mov rsi, b
            mov rdx, l
            syscall
        else
            printv fd, b, l, more
        end if
}
