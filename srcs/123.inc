macro setfsgid gid {
    if gid eq rdi
    else if gid eq | gid eq 0
        xors edi
    else if gid in <rregs>
        mov rdi, gid
    else if gid eqtype 0 & _k_edi = _ep & _v_edi = gid
    else if gid eqtype 0 & gid >= -128 & gid <= 127
        pp gid, rdi
        _kv edi, gid
    else if gid eqtype 0 & (gid < 0 | gid > 0FFFFFFFFh)
        mov rdi, gid
        _kv edi, gid
    else if gid eqtype 0
        mov edi, gid
        _kv edi, gid
    else
        mov edi, gid
    end if
    pp 123, rax
    syscall
}
