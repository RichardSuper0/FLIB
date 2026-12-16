macro fsmount fs_fd, flags, ms_flags {
    if fs_fd eq rdi
    else if fs_fd eq | fs_fd eq 0
        xors edi
    else if fs_fd in <rregs>
        mov rdi, fs_fd
    else if fs_fd eqtype 0 & _k_edi = _ep & _v_edi = fs_fd
    else if fs_fd eqtype 0 & fs_fd >= -128 & fs_fd <= 127
        pp fs_fd, rdi
        _kv edi, fs_fd
    else if fs_fd eqtype 0 & (fs_fd < 0 | fs_fd > 0FFFFFFFFh)
        mov rdi, fs_fd
        _kv edi, fs_fd
    else if fs_fd eqtype 0
        mov edi, fs_fd
        _kv edi, fs_fd
    else
        mov edi, fs_fd
    end if
    if flags eq rsi
    else if flags eq | flags eq 0
        xors esi
    else if flags in <rregs>
        mov rsi, flags
    else if flags eqtype 0 & _k_esi = _ep & _v_esi = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, rsi
        _kv esi, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov rsi, flags
        _kv esi, flags
    else if flags eqtype 0
        mov esi, flags
        _kv esi, flags
    else
        mov esi, flags
    end if
    if ms_flags eq rdx
    else if ms_flags eq | ms_flags eq 0
        xors edx
    else if ms_flags in <rregs>
        mov rdx, ms_flags
    else if ms_flags eqtype 0 & _k_edx = _ep & _v_edx = ms_flags
    else if ms_flags eqtype 0 & ms_flags >= -128 & ms_flags <= 127
        pp ms_flags, rdx
        _kv edx, ms_flags
    else if ms_flags eqtype 0 & (ms_flags < 0 | ms_flags > 0FFFFFFFFh)
        mov rdx, ms_flags
        _kv edx, ms_flags
    else if ms_flags eqtype 0
        mov edx, ms_flags
        _kv edx, ms_flags
    else
        mov edx, ms_flags
    end if
    mov eax, 432
    syscall
}
