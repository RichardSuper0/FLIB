macro io_uring_register fd, opcode, arg, nr_args {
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
    if opcode eq rsi
    else if opcode eq | opcode eq 0
        xors esi
    else if opcode in <rregs>
        mov rsi, opcode
    else if opcode eqtype 0 & opcode >= -128 & opcode <= 127
        pp opcode, rsi
    else if opcode eqtype 0 & (opcode < 0 | opcode > 0FFFFFFFFh)
        mov rsi, opcode
    else
        mov esi, opcode
    end if
    if arg eq rdx
    else if arg eq | arg eq 0
        xors edx
    else if arg in <rregs>
        mov rdx, arg
    else
        mov edx, arg
    end if
    if nr_args eq r10
    else if nr_args eq | nr_args eq 0
        xors r10d
    else if nr_args in <rregs>
        mov r10, nr_args
    else if nr_args eqtype 0 & nr_args >= -128 & nr_args <= 127
        pp nr_args, r10
    else if nr_args eqtype 0 & (nr_args < 0 | nr_args > 0FFFFFFFFh)
        mov r10, nr_args
    else
        mov r10d, nr_args
    end if
    mov eax, 427
    syscall
}
