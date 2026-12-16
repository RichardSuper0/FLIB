macro print fd, m, l, [more] {
    common
        if more eq
            if fd eq rdi
            else if fd eq | fd eq 0
                xors edi
            else if fd in <rregs>
                mov rdi, fd
            else if fd eqtype 0 & _k_edi = _ep & _v_edi = fd
            else if fd eqtype 0 & fd >= -128 & fd <= 127
                pp fd, rdi
                _kv edi, fd
            else if fd eqtype 0 & (fd < 0 | fd > 0FFFFFFFFh)
                mov rdi, fd
                _kv edi, fd
            else if fd eqtype 0
                mov edi, fd
                _kv edi, fd
            else
                mov edi, fd
            end if
            if m eq rsi
            else if m eq | m eq 0
                xors esi
            else if m in <rregs>
                mov rsi, m
            else if m eqtype 0 & _k_esi = _ep & _v_esi = m
            else if m eqtype 0
                mov esi, m
                _kv esi, m
            else
                mov esi, m
            end if
            if l eq rdx
            else if l eq | l eq 0
                xors edx
            else if l in <rregs>
                mov rdx, l
            else if l eqtype 0 & _k_edx = _ep & _v_edx = l
            else if l eqtype 0 & l >= -128 & l <= 127
                pp l, rdx
                _kv edx, l
            else if l eqtype 0 & (l < 0 | l > 0FFFFFFFFh)
                mov rdx, l
                _kv edx, l
            else if l eqtype 0
                mov edx, l
                _kv edx, l
            else
                mov edx, l
            end if
            pp 1, rax
            syscall
        else
            printv fd, m, l, more
        end if
}
