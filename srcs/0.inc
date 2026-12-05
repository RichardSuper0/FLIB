macro read fd, b, l, [more] {
    common
        if more eq
            if fd eq rdi
            else if fd eq | fd eq 0
                xors edi
            else if fd in <rregs>
                mov rdi, fd
            else if fd eqtype 0 & fd >= -128 & fd <= 127
                pp fd, rdi
            else if fd eqtype 0 & (fd < 0 | fd > 0FFFFFFFFh)
                mov rdi, fd
            else
                mov edi, fd
            end if
            if b eq rsi
            else if b eq | b eq 0
                xors esi
            else if b in <rregs>
                mov rsi, b
            else
                mov esi, b
            end if
            if l eq rdx
            else if l eq | l eq 0
                xors edx
            else if l in <rregs>
                mov rdx, l
            else if l eqtype 0 & l >= -128 & l <= 127
                pp l, rdx
            else if l eqtype 0 & (l < 0 | l > 0FFFFFFFFh)
                mov rdx, l
            else
                mov edx, l
            end if
            xors eax
            syscall
        else
            readv fd, b, l, more
        end if
}
