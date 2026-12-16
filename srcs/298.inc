macro perf_event_open attr_uptr, pid, cpu, group_fd, flags {
    if attr_uptr eq rdi
    else if attr_uptr eq | attr_uptr eq 0
        xors edi
    else if attr_uptr in <rregs>
        mov rdi, attr_uptr
    else if attr_uptr eqtype 0 & _k_edi = _ep & _v_edi = attr_uptr
    else if attr_uptr eqtype 0
        mov edi, attr_uptr
        _kv edi, attr_uptr
    else
        mov edi, attr_uptr
    end if
    if pid eq rsi
    else if pid eq | pid eq 0
        xors esi
    else if pid in <rregs>
        mov rsi, pid
    else if pid eqtype 0 & _k_esi = _ep & _v_esi = pid
    else if pid eqtype 0 & pid >= -128 & pid <= 127
        pp pid, rsi
        _kv esi, pid
    else if pid eqtype 0 & (pid < 0 | pid > 0FFFFFFFFh)
        mov rsi, pid
        _kv esi, pid
    else if pid eqtype 0
        mov esi, pid
        _kv esi, pid
    else
        mov esi, pid
    end if
    if cpu eq rdx
    else if cpu eq | cpu eq 0
        xors edx
    else if cpu in <rregs>
        mov rdx, cpu
    else if cpu eqtype 0 & _k_edx = _ep & _v_edx = cpu
    else if cpu eqtype 0 & cpu >= -128 & cpu <= 127
        pp cpu, rdx
        _kv edx, cpu
    else if cpu eqtype 0 & (cpu < 0 | cpu > 0FFFFFFFFh)
        mov rdx, cpu
        _kv edx, cpu
    else if cpu eqtype 0
        mov edx, cpu
        _kv edx, cpu
    else
        mov edx, cpu
    end if
    if group_fd eq r10
    else if group_fd eq | group_fd eq 0
        xors r10d
    else if group_fd in <rregs>
        mov r10, group_fd
    else if group_fd eqtype 0 & _k_r10d = _ep & _v_r10d = group_fd
    else if group_fd eqtype 0 & group_fd >= -128 & group_fd <= 127
        pp group_fd, r10
        _kv r10d, group_fd
    else if group_fd eqtype 0 & (group_fd < 0 | group_fd > 0FFFFFFFFh)
        mov r10, group_fd
        _kv r10d, group_fd
    else if group_fd eqtype 0
        mov r10d, group_fd
        _kv r10d, group_fd
    else
        mov r10d, group_fd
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
    mov eax, 298
    syscall
}
