
macro read fd, b, l, [more] {
    common
        if more eq
            xor eax, eax
            if fd eq 0
                xor edi, edi
            else
                mov edi, fd
            end if
            if b in <rregs>
                mov rsi, b
            else
                mov esi, b
            end if
            if l eq 0
                xor edx, edx
            else if l eqtype 0 & l >= -128 & l <= 127
                pp l, rdx
            else if l in <rregs>
                mov rdx, l
            else
                mov edx, l
            end if
            syscall
        else
            readv fd, b, l, more
        end if
}
