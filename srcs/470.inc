macro listns req, ns_ids, nr_ns_ids, flags {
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
    if ns_ids eq rsi
    else if ns_ids eq | ns_ids eq 0
        xors esi
    else if ns_ids in <rregs>
        mov rsi, ns_ids
    else if ns_ids eqtype 0 & _k_esi = _ep & _v_esi = ns_ids
    else if ns_ids eqtype 0
        mov esi, ns_ids
        _kv esi, ns_ids
    else
        mov esi, ns_ids
    end if
    if nr_ns_ids eq rdx
    else if nr_ns_ids eq | nr_ns_ids eq 0
        xors edx
    else if nr_ns_ids in <rregs>
        mov rdx, nr_ns_ids
    else if nr_ns_ids eqtype 0 & _k_edx = _ep & _v_edx = nr_ns_ids
    else if nr_ns_ids eqtype 0 & nr_ns_ids >= -128 & nr_ns_ids <= 127
        pp nr_ns_ids, rdx
        _kv edx, nr_ns_ids
    else if nr_ns_ids eqtype 0 & (nr_ns_ids < 0 | nr_ns_ids > 0FFFFFFFFh)
        mov rdx, nr_ns_ids
        _kv edx, nr_ns_ids
    else if nr_ns_ids eqtype 0
        mov edx, nr_ns_ids
        _kv edx, nr_ns_ids
    else
        mov edx, nr_ns_ids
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
    mov eax, 470
    syscall
}
