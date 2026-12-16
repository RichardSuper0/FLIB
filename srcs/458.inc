macro listmount req, mnt_ids, nr_mnt_ids, flags {
    if req eq rdi
    else if req eq | req eq 0
        xors edi
    else if req in <rregs>
        mov rdi, req
    else if req eqtype 0 & _k_edi = _ep & _v_edi = req
    else if req eqtype 0
        mov edi, req
        _kv edi, req
    else
        mov edi, req
    end if
    if mnt_ids eq rsi
    else if mnt_ids eq | mnt_ids eq 0
        xors esi
    else if mnt_ids in <rregs>
        mov rsi, mnt_ids
    else if mnt_ids eqtype 0 & _k_esi = _ep & _v_esi = mnt_ids
    else if mnt_ids eqtype 0
        mov esi, mnt_ids
        _kv esi, mnt_ids
    else
        mov esi, mnt_ids
    end if
    if nr_mnt_ids eq rdx
    else if nr_mnt_ids eq | nr_mnt_ids eq 0
        xors edx
    else if nr_mnt_ids in <rregs>
        mov rdx, nr_mnt_ids
    else if nr_mnt_ids eqtype 0 & _k_edx = _ep & _v_edx = nr_mnt_ids
    else if nr_mnt_ids eqtype 0 & nr_mnt_ids >= -128 & nr_mnt_ids <= 127
        pp nr_mnt_ids, rdx
        _kv edx, nr_mnt_ids
    else if nr_mnt_ids eqtype 0 & (nr_mnt_ids < 0 | nr_mnt_ids > 0FFFFFFFFh)
        mov rdx, nr_mnt_ids
        _kv edx, nr_mnt_ids
    else if nr_mnt_ids eqtype 0
        mov edx, nr_mnt_ids
        _kv edx, nr_mnt_ids
    else
        mov edx, nr_mnt_ids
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
    mov eax, 458
    syscall
}
