macro kexec_load ent, nr_segments, segments, flags {
    if ent eq rdi
    else if ent eq | ent eq 0
        xors edi
    else if ent in <rregs>
        mov rdi, ent
    else if ent eqtype 0 & _k_edi = _ep & _v_edi = ent
    else if ent eqtype 0 & ent >= -128 & ent <= 127
        pp ent, rdi
        _kv edi, ent
    else if ent eqtype 0 & (ent < 0 | ent > 0FFFFFFFFh)
        mov rdi, ent
        _kv edi, ent
    else if ent eqtype 0
        mov edi, ent
        _kv edi, ent
    else
        mov edi, ent
    end if
    if nr_segments eq rsi
    else if nr_segments eq | nr_segments eq 0
        xors esi
    else if nr_segments in <rregs>
        mov rsi, nr_segments
    else if nr_segments eqtype 0 & _k_esi = _ep & _v_esi = nr_segments
    else if nr_segments eqtype 0 & nr_segments >= -128 & nr_segments <= 127
        pp nr_segments, rsi
        _kv esi, nr_segments
    else if nr_segments eqtype 0 & (nr_segments < 0 | nr_segments > 0FFFFFFFFh)
        mov rsi, nr_segments
        _kv esi, nr_segments
    else if nr_segments eqtype 0
        mov esi, nr_segments
        _kv esi, nr_segments
    else
        mov esi, nr_segments
    end if
    if segments eq rdx
    else if segments eq | segments eq 0
        xors edx
    else if segments in <rregs>
        mov rdx, segments
    else if segments eqtype 0 & _k_edx = _ep & _v_edx = segments
    else if segments eqtype 0
        mov edx, segments
        _kv edx, segments
    else
        mov edx, segments
    end if
    if flags eq r10
    else if flags eq | flags eq 0
        xors r10d
    else if flags in <rregs>
        mov r10, flags
    else if flags eqtype 0 & _k_r10d = _ep & _v_r10d = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r10
        _kv r10d, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r10, flags
        _kv r10d, flags
    else if flags eqtype 0
        mov r10d, flags
        _kv r10d, flags
    else
        mov r10d, flags
    end if
    xors eax
    mov al, 246
    syscall
}
