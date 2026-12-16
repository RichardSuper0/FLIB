macro move_pages pid, nr_pages, pages, nodes, status, flags {
    if pid eq rdi
    else if pid eq | pid eq 0
        xors edi
    else if pid in <rregs>
        mov rdi, pid
    else if pid eqtype 0 & _k_edi = _ep & _v_edi = pid
    else if pid eqtype 0 & pid >= -128 & pid <= 127
        pp pid, rdi
        _kv edi, pid
    else if pid eqtype 0 & (pid < 0 | pid > 0FFFFFFFFh)
        mov rdi, pid
        _kv edi, pid
    else if pid eqtype 0
        mov edi, pid
        _kv edi, pid
    else
        mov edi, pid
    end if
    if nr_pages eq rsi
    else if nr_pages eq | nr_pages eq 0
        xors esi
    else if nr_pages in <rregs>
        mov rsi, nr_pages
    else if nr_pages eqtype 0 & _k_esi = _ep & _v_esi = nr_pages
    else if nr_pages eqtype 0 & nr_pages >= -128 & nr_pages <= 127
        pp nr_pages, rsi
        _kv esi, nr_pages
    else if nr_pages eqtype 0 & (nr_pages < 0 | nr_pages > 0FFFFFFFFh)
        mov rsi, nr_pages
        _kv esi, nr_pages
    else if nr_pages eqtype 0
        mov esi, nr_pages
        _kv esi, nr_pages
    else
        mov esi, nr_pages
    end if
    if pages eq rdx
    else if pages eq | pages eq 0
        xors edx
    else if pages in <rregs>
        mov rdx, pages
    else if pages eqtype 0 & _k_edx = _ep & _v_edx = pages
    else if pages eqtype 0
        mov edx, pages
        _kv edx, pages
    else
        mov edx, pages
    end if
    if nodes eq r10
    else if nodes eq | nodes eq 0
        xors r10d
    else if nodes in <rregs>
        mov r10, nodes
    else if nodes eqtype 0 & _k_r10d = _ep & _v_r10d = nodes
    else if nodes eqtype 0
        mov r10d, nodes
        _kv r10d, nodes
    else
        mov r10d, nodes
    end if
    if status eq r8
    else if status eq | status eq 0
        xors r8d
    else if status in <rregs>
        mov r8, status
    else if status eqtype 0 & _k_r8d = _ep & _v_r8d = status
    else if status eqtype 0
        mov r8d, status
        _kv r8d, status
    else
        mov r8d, status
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
    mov eax, 279
    syscall
}
