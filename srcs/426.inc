macro io_uring_enter fd, to_submit, min_complete, flags, sig, sigsz {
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
    if to_submit eq rsi
    else if to_submit eq | to_submit eq 0
        xors esi
    else if to_submit in <rregs>
        mov rsi, to_submit
    else if to_submit eqtype 0 & to_submit >= -128 & to_submit <= 127
        pp to_submit, rsi
    else if to_submit eqtype 0 & (to_submit < 0 | to_submit > 0FFFFFFFFh)
        mov rsi, to_submit
    else
        mov esi, to_submit
    end if
    if min_complete eq rdx
    else if min_complete eq | min_complete eq 0
        xors edx
    else if min_complete in <rregs>
        mov rdx, min_complete
    else if min_complete eqtype 0 & min_complete >= -128 & min_complete <= 127
        pp min_complete, rdx
    else if min_complete eqtype 0 & (min_complete < 0 | min_complete > 0FFFFFFFFh)
        mov rdx, min_complete
    else
        mov edx, min_complete
    end if
    if flags eq r10
    else if flags eq | flags eq 0
        xors r10d
    else if flags in <rregs>
        mov r10, flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r10
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r10, flags
    else
        mov r10d, flags
    end if
    if sig eq r8
    else if sig eq | sig eq 0
        xors r8d
    else if sig in <rregs>
        mov r8, sig
    else
        mov r8d, sig
    end if
    if sigsz eq r9
    else if sigsz eq | sigsz eq 0
        xors r9d
    else if sigsz in <rregs>
        mov r9, sigsz
    else if sigsz eqtype 0 & sigsz >= -128 & sigsz <= 127
        pp sigsz, r9
    else if sigsz eqtype 0 & (sigsz < 0 | sigsz > 0FFFFFFFFh)
        mov r9, sigsz
    else
        mov r9d, sigsz
    end if
    mov eax, 426
    syscall
}
