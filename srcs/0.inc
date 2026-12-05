macro read fd, b, l, [more] {
    common
        if more eq
            if fd eq 0
                xor edi, edi
            else if fd eqtype 0 & fd >= -128 & fd <= 127
                pp fd, rdi
            else if fd in <rregs>
                mov rdi, fd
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
            xor eax, eax
            syscall
        else
            readv fd, b, l, more
        end if
}

