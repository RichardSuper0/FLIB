macro move_mount from_dfd, from_path, to_dfd, to_path, ms_flags {
    if from_dfd eq rdi
    else if from_dfd eq | from_dfd eq 0
        xors edi
    else if from_dfd in <rregs>
        mov rdi, from_dfd
    else if from_dfd eqtype 0 & _k_edi = _ep & _v_edi = from_dfd
    else if from_dfd eqtype 0 & from_dfd >= -128 & from_dfd <= 127
        pp from_dfd, rdi
        _kv edi, from_dfd
    else if from_dfd eqtype 0 & (from_dfd < 0 | from_dfd > 0FFFFFFFFh)
        mov rdi, from_dfd
        _kv edi, from_dfd
    else if from_dfd eqtype 0
        mov edi, from_dfd
        _kv edi, from_dfd
    else
        mov edi, from_dfd
    end if
    if from_path eq rsi
    else if from_path eq | from_path eq 0
        xors esi
    else if from_path in <rregs>
        mov rsi, from_path
    else if from_path eqtype 0 & _k_esi = _ep & _v_esi = from_path
    else if from_path eqtype 0
        mov esi, from_path
        _kv esi, from_path
    else
        mov esi, from_path
    end if
    if to_dfd eq rdx
    else if to_dfd eq | to_dfd eq 0
        xors edx
    else if to_dfd in <rregs>
        mov rdx, to_dfd
    else if to_dfd eqtype 0 & _k_edx = _ep & _v_edx = to_dfd
    else if to_dfd eqtype 0 & to_dfd >= -128 & to_dfd <= 127
        pp to_dfd, rdx
        _kv edx, to_dfd
    else if to_dfd eqtype 0 & (to_dfd < 0 | to_dfd > 0FFFFFFFFh)
        mov rdx, to_dfd
        _kv edx, to_dfd
    else if to_dfd eqtype 0
        mov edx, to_dfd
        _kv edx, to_dfd
    else
        mov edx, to_dfd
    end if
    if to_path eq r10
    else if to_path eq | to_path eq 0
        xors r10d
    else if to_path in <rregs>
        mov r10, to_path
    else if to_path eqtype 0 & _k_r10d = _ep & _v_r10d = to_path
    else if to_path eqtype 0
        mov r10d, to_path
        _kv r10d, to_path
    else
        mov r10d, to_path
    end if
    if ms_flags eq r8
    else if ms_flags eq | ms_flags eq 0
        xors r8d
    else if ms_flags in <rregs>
        mov r8, ms_flags
    else if ms_flags eqtype 0 & _k_r8d = _ep & _v_r8d = ms_flags
    else if ms_flags eqtype 0 & ms_flags >= -128 & ms_flags <= 127
        pp ms_flags, r8
        _kv r8d, ms_flags
    else if ms_flags eqtype 0 & (ms_flags < 0 | ms_flags > 0FFFFFFFFh)
        mov r8, ms_flags
        _kv r8d, ms_flags
    else if ms_flags eqtype 0
        mov r8d, ms_flags
        _kv r8d, ms_flags
    else
        mov r8d, ms_flags
    end if
    mov eax, 429
    syscall
}
