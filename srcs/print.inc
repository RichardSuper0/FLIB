if ~ defined STD_PRINT_INC
define STD_PRINT_INC

_p_on  = 0
_p_cnt = 0

macro _flush {
    if _p_on
        if _p_cnt = 1
            _p_s
        else
            _p_v
            mov eax, 20
            mov edi, _p_fd
            mov rsi, rsp
            mov edx, _p_cnt
            syscall
            add rsp, _p_cnt * 16
        end if
        _p_on  = 0
        _p_cnt = 0
    end if
}

macro print fd, [a] {
    common
        if _p_on & ~ (fd eq _p_fd)
            _flush
        end if
        local ..n, ..h, ..i
        ..n = 0
    forward
        ..n = ..n + 1
    common
        ..h = ..n / 2
        ..i = 0
        if ~ _p_on
            _p_on = 1
            define _p_fd fd
            macro _p_v \{\}
        end if
    forward
        if ..i < ..h
            define _b#..i a
            if _p_cnt = 0 & ..h = 1
                macro _p_s \{
                    mov eax, 1
                    mov edi, fd
                    mov rsi, a
            \}
            end if
        else
            ..k = ..i - ..h
            match b, _b#..k \{
                macro _p_v \\{
                    push qword a
                    push qword b
                    _p_v
                \\}
            \}
            if _p_cnt = 0 & ..h = 1
                macro _p_s \{
                    _p_s
                    mov rdx, a
                    syscall
                \}
            end if
        end if
        ..i = ..i + 1
    common
        _p_cnt = _p_cnt + ..h
}

irp i, exit, ret, jmp, call {
    macro i [p] \{
        common
            _flush
            i p
    \}
}

end if
