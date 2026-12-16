macro kexec_file_load kernel_fd, initrd_fd, cmdline_len, cmdline_ptr, flags {
    if kernel_fd eq rdi
    else if kernel_fd eq | kernel_fd eq 0
        xors edi
    else if kernel_fd in <rregs>
        mov rdi, kernel_fd
    else if kernel_fd eqtype 0 & _k_edi = _ep & _v_edi = kernel_fd
    else if kernel_fd eqtype 0 & kernel_fd >= -128 & kernel_fd <= 127
        pp kernel_fd, rdi
        _kv edi, kernel_fd
    else if kernel_fd eqtype 0 & (kernel_fd < 0 | kernel_fd > 0FFFFFFFFh)
        mov rdi, kernel_fd
        _kv edi, kernel_fd
    else if kernel_fd eqtype 0
        mov edi, kernel_fd
        _kv edi, kernel_fd
    else
        mov edi, kernel_fd
    end if
    if initrd_fd eq rsi
    else if initrd_fd eq | initrd_fd eq 0
        xors esi
    else if initrd_fd in <rregs>
        mov rsi, initrd_fd
    else if initrd_fd eqtype 0 & _k_esi = _ep & _v_esi = initrd_fd
    else if initrd_fd eqtype 0 & initrd_fd >= -128 & initrd_fd <= 127
        pp initrd_fd, rsi
        _kv esi, initrd_fd
    else if initrd_fd eqtype 0 & (initrd_fd < 0 | initrd_fd > 0FFFFFFFFh)
        mov rsi, initrd_fd
        _kv esi, initrd_fd
    else if initrd_fd eqtype 0
        mov esi, initrd_fd
        _kv esi, initrd_fd
    else
        mov esi, initrd_fd
    end if
    if cmdline_len eq rdx
    else if cmdline_len eq | cmdline_len eq 0
        xors edx
    else if cmdline_len in <rregs>
        mov rdx, cmdline_len
    else if cmdline_len eqtype 0 & _k_edx = _ep & _v_edx = cmdline_len
    else if cmdline_len eqtype 0 & cmdline_len >= -128 & cmdline_len <= 127
        pp cmdline_len, rdx
        _kv edx, cmdline_len
    else if cmdline_len eqtype 0 & (cmdline_len < 0 | cmdline_len > 0FFFFFFFFh)
        mov rdx, cmdline_len
        _kv edx, cmdline_len
    else if cmdline_len eqtype 0
        mov edx, cmdline_len
        _kv edx, cmdline_len
    else
        mov edx, cmdline_len
    end if
    if cmdline_ptr eq r10
    else if cmdline_ptr eq | cmdline_ptr eq 0
        xors r10d
    else if cmdline_ptr in <rregs>
        mov r10, cmdline_ptr
    else if cmdline_ptr eqtype 0 & _k_r10d = _ep & _v_r10d = cmdline_ptr
    else if cmdline_ptr eqtype 0
        mov r10d, cmdline_ptr
        _kv r10d, cmdline_ptr
    else
        mov r10d, cmdline_ptr
    end if
    if flags eq r8
    else if flags eq | flags eq 0
        xors r8d
    else if flags in <rregs>
        mov r8, flags
    else if flags eqtype 0 & _k_r8d = _ep & _v_r8d = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r8
        _kv r8d, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r8, flags
        _kv r8d, flags
    else if flags eqtype 0
        mov r8d, flags
        _kv r8d, flags
    else
        mov r8d, flags
    end if
    mov eax, 320
    syscall
}
