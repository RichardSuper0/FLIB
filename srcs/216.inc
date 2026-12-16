macro remap_file_pages start, size, prot, pgoff, flags {
    if start eq rdi
    else if start eq | start eq 0
        xors edi
    else if start in <rregs>
        mov rdi, start
    else if start eqtype 0 & _k_edi = _ep & _v_edi = start
    else if start eqtype 0 & start >= -128 & start <= 127
        pp start, rdi
        _kv edi, start
    else if start eqtype 0 & (start < 0 | start > 0FFFFFFFFh)
        mov rdi, start
        _kv edi, start
    else if start eqtype 0
        mov edi, start
        _kv edi, start
    else
        mov edi, start
    end if
    if size eq rsi
    else if size eq | size eq 0
        xors esi
    else if size in <rregs>
        mov rsi, size
    else if size eqtype 0 & _k_esi = _ep & _v_esi = size
    else if size eqtype 0 & size >= -128 & size <= 127
        pp size, rsi
        _kv esi, size
    else if size eqtype 0 & (size < 0 | size > 0FFFFFFFFh)
        mov rsi, size
        _kv esi, size
    else if size eqtype 0
        mov esi, size
        _kv esi, size
    else
        mov esi, size
    end if
    if prot eq rdx
    else if prot eq | prot eq 0
        xors edx
    else if prot in <rregs>
        mov rdx, prot
    else if prot eqtype 0 & _k_edx = _ep & _v_edx = prot
    else if prot eqtype 0 & prot >= -128 & prot <= 127
        pp prot, rdx
        _kv edx, prot
    else if prot eqtype 0 & (prot < 0 | prot > 0FFFFFFFFh)
        mov rdx, prot
        _kv edx, prot
    else if prot eqtype 0
        mov edx, prot
        _kv edx, prot
    else
        mov edx, prot
    end if
    if pgoff eq r10
    else if pgoff eq | pgoff eq 0
        xors r10d
    else if pgoff in <rregs>
        mov r10, pgoff
    else if pgoff eqtype 0 & _k_r10d = _ep & _v_r10d = pgoff
    else if pgoff eqtype 0 & pgoff >= -128 & pgoff <= 127
        pp pgoff, r10
        _kv r10d, pgoff
    else if pgoff eqtype 0 & (pgoff < 0 | pgoff > 0FFFFFFFFh)
        mov r10, pgoff
        _kv r10d, pgoff
    else if pgoff eqtype 0
        mov r10d, pgoff
        _kv r10d, pgoff
    else
        mov r10d, pgoff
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
    xors eax
    mov al, 216
    syscall
}
