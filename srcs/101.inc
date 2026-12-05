macro ptrace request, pid, addr, data {
    if request eq rdi
    else if request eq | request eq 0
        xors edi
    else if request in <rregs>
        mov rdi, request
    else if request eqtype 0 & request >= -128 & request <= 127
        pp request, rdi
    else if request eqtype 0 & (request < 0 | request > 0FFFFFFFFh)
        mov rdi, request
    else
        mov edi, request
    end if
    if pid eq rsi
    else if pid eq | pid eq 0
        xors esi
    else if pid in <rregs>
        mov rsi, pid
    else if pid eqtype 0 & pid >= -128 & pid <= 127
        pp pid, rsi
    else if pid eqtype 0 & (pid < 0 | pid > 0FFFFFFFFh)
        mov rsi, pid
    else
        mov esi, pid
    end if
    if addr eq rdx
    else if addr eq | addr eq 0
        xors edx
    else if addr in <rregs>
        mov rdx, addr
    else if addr eqtype 0 & addr >= -128 & addr <= 127
        pp addr, rdx
    else if addr eqtype 0 & (addr < 0 | addr > 0FFFFFFFFh)
        mov rdx, addr
    else
        mov edx, addr
    end if
    if data eq r10
    else if data eq | data eq 0
        xors r10d
    else if data in <rregs>
        mov r10, data
    else if data eqtype 0 & data >= -128 & data <= 127
        pp data, r10
    else if data eqtype 0 & (data < 0 | data > 0FFFFFFFFh)
        mov r10, data
    else
        mov r10d, data
    end if
    pp 101, rax
    syscall
}
