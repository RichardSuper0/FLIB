
macro printv fd, [m, l] {
    common
        local ..n
        ..n = 0
    reverse
        ..n = ..n + 1
        push l
        push m
    common
        mov rsi, rsp
        if fd eq 0
            xor edi, edi
        else if fd eqtype 0 & fd >= -128 & fd <= 127
            pp fd, rdi
        else if fd in <rregs>
            mov rdi, fd
        else
            mov edi, fd
        end if
        if ..n <= 127
            pp ..n, rdx
        else
            mov edx, ..n
        end if
        pp 20, rax
        syscall
}

