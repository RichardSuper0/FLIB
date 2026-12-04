macro read fd, b, l, [more] {
    common
        if more eq
            xor eax, eax
            if fd eq 0
                xor edi, edi
            else
                mov edi, fd
            end if
            mov rsi, b
            mov rdx, l
            syscall
        else
            readv fd, b, l, more
        end if
}
