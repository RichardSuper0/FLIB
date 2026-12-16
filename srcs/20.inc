macro printv fd, [m, l] {
    common
        local ..n
        ..n = 0
    reverse
        ..n = ..n + 1
        push l
        push m
    common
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
        mov rsi, rsp
        if ..n <= 127
            pp ..n, rdx
        else
            mov edx, ..n
        end if
        pp 20, rax
        syscall
}
