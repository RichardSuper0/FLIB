macro copy_file_range fd_in, off_in, fd_out, off_out, len, flags {
    if fd_in eq rdi
    else if fd_in eq | fd_in eq 0
        xors edi
    else if fd_in in <rregs>
        mov rdi, fd_in
    else if fd_in eqtype 0 & _k_edi = _ep & _v_edi = fd_in
    else if fd_in eqtype 0 & fd_in >= -128 & fd_in <= 127
        pp fd_in, rdi
        _kv edi, fd_in
    else if fd_in eqtype 0 & (fd_in < 0 | fd_in > 0FFFFFFFFh)
        mov rdi, fd_in
        _kv edi, fd_in
    else if fd_in eqtype 0
        mov edi, fd_in
        _kv edi, fd_in
    else
        mov edi, fd_in
    end if
    if off_in eq rsi
    else if off_in eq | off_in eq 0
        xors esi
    else if off_in in <rregs>
        mov rsi, off_in
    else if off_in eqtype 0 & _k_esi = _ep & _v_esi = off_in
    else if off_in eqtype 0
        mov esi, off_in
        _kv esi, off_in
    else
        mov esi, off_in
    end if
    if fd_out eq rdx
    else if fd_out eq | fd_out eq 0
        xors edx
    else if fd_out in <rregs>
        mov rdx, fd_out
    else if fd_out eqtype 0 & _k_edx = _ep & _v_edx = fd_out
    else if fd_out eqtype 0 & fd_out >= -128 & fd_out <= 127
        pp fd_out, rdx
        _kv edx, fd_out
    else if fd_out eqtype 0 & (fd_out < 0 | fd_out > 0FFFFFFFFh)
        mov rdx, fd_out
        _kv edx, fd_out
    else if fd_out eqtype 0
        mov edx, fd_out
        _kv edx, fd_out
    else
        mov edx, fd_out
    end if
    if off_out eq r10
    else if off_out eq | off_out eq 0
        xors r10d
    else if off_out in <rregs>
        mov r10, off_out
    else if off_out eqtype 0 & _k_r10d = _ep & _v_r10d = off_out
    else if off_out eqtype 0
        mov r10d, off_out
        _kv r10d, off_out
    else
        mov r10d, off_out
    end if
    if len eq r8
    else if len eq | len eq 0
        xors r8d
    else if len in <rregs>
        mov r8, len
    else if len eqtype 0 & _k_r8d = _ep & _v_r8d = len
    else if len eqtype 0 & len >= -128 & len <= 127
        pp len, r8
        _kv r8d, len
    else if len eqtype 0 & (len < 0 | len > 0FFFFFFFFh)
        mov r8, len
        _kv r8d, len
    else if len eqtype 0
        mov r8d, len
        _kv r8d, len
    else
        mov r8d, len
    end if
    if flags eq r9
    else if flags eq | flags eq 0
        xors r9d
    else if flags in <rregs>
        mov r9, flags
    else if flags eqtype 0 & _k_r9d = _ep & _v_r9d = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r9
        _kv r9d, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r9, flags
        _kv r9d, flags
    else if flags eqtype 0
        mov r9d, flags
        _kv r9d, flags
    else
        mov r9d, flags
    end if
    mov eax, 326
    syscall
}
