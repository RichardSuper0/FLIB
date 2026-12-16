macro unshare unshare_flags {
    if unshare_flags eq rdi
    else if unshare_flags eq | unshare_flags eq 0
        xors edi
    else if unshare_flags in <rregs>
        mov rdi, unshare_flags
    else if unshare_flags eqtype 0 & _k_edi = _ep & _v_edi = unshare_flags
    else if unshare_flags eqtype 0 & unshare_flags >= -128 & unshare_flags <= 127
        pp unshare_flags, rdi
        _kv edi, unshare_flags
    else if unshare_flags eqtype 0 & (unshare_flags < 0 | unshare_flags > 0FFFFFFFFh)
        mov rdi, unshare_flags
        _kv edi, unshare_flags
    else if unshare_flags eqtype 0
        mov edi, unshare_flags
        _kv edi, unshare_flags
    else
        mov edi, unshare_flags
    end if
    mov eax, 272
    syscall
}
