macro setfsuid uid {
    if uid eq rdi
    else if uid eq | uid eq 0
        xors edi
    else if uid in <rregs>
        mov rdi, uid
    else if uid eqtype 0 & _k_edi = _ep & _v_edi = uid
    else if uid eqtype 0 & uid >= -128 & uid <= 127
        pp uid, rdi
        _kv edi, uid
    else if uid eqtype 0 & (uid < 0 | uid > 0FFFFFFFFh)
        mov rdi, uid
        _kv edi, uid
    else if uid eqtype 0
        mov edi, uid
        _kv edi, uid
    else
        mov edi, uid
    end if
    pp 122, rax
    syscall
}
