macro membarrier cmd, flags, cpu_id {
    if cmd eq rdi
    else if cmd eq | cmd eq 0
        xors edi
    else if cmd in <rregs>
        mov rdi, cmd
    else if cmd eqtype 0 & _k_edi = _ep & _v_edi = cmd
    else if cmd eqtype 0 & cmd >= -128 & cmd <= 127
        pp cmd, rdi
        _kv edi, cmd
    else if cmd eqtype 0 & (cmd < 0 | cmd > 0FFFFFFFFh)
        mov rdi, cmd
        _kv edi, cmd
    else if cmd eqtype 0
        mov edi, cmd
        _kv edi, cmd
    else
        mov edi, cmd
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
    if cpu_id eq rdx
    else if cpu_id eq | cpu_id eq 0
        xors edx
    else if cpu_id in <rregs>
        mov rdx, cpu_id
    else if cpu_id eqtype 0 & _k_edx = _ep & _v_edx = cpu_id
    else if cpu_id eqtype 0 & cpu_id >= -128 & cpu_id <= 127
        pp cpu_id, rdx
        _kv edx, cpu_id
    else if cpu_id eqtype 0 & (cpu_id < 0 | cpu_id > 0FFFFFFFFh)
        mov rdx, cpu_id
        _kv edx, cpu_id
    else if cpu_id eqtype 0
        mov edx, cpu_id
        _kv edx, cpu_id
    else
        mov edx, cpu_id
    end if
    mov eax, 324
    syscall
}
