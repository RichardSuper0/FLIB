macro printv fd, [a] {
    common
        local ..n, ..h, ..i
        ..n = 0
    forward
        ..n = ..n + 1
    common
        ..h = ..n / 2
        ..i = 0
    forward
        if ..i < ..h
            mov qword [rsp - (..h - ..i)*16], a
        else
            mov qword [rsp - (..h - (..i - ..h))*16 + 8], a
        end if
        ..i = ..i + 1
    common
        lea rsi, [rsp - ..h*16]
        mov eax, 20
        mov edi, fd
        mov edx, ..h
        syscall
}
