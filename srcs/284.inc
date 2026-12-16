macro eventfd count {
    if count eq rdi
    else if count eq | count eq 0
        xors edi
    else if count in <rregs>
        mov rdi, count
    else if count eqtype 0 & _k_edi = _ep & _v_edi = count
    else if count eqtype 0 & count >= -128 & count <= 127
        pp count, rdi
        _kv edi, count
    else if count eqtype 0 & (count < 0 | count > 0FFFFFFFFh)
        mov rdi, count
        _kv edi, count
    else if count eqtype 0
        mov edi, count
        _kv edi, count
    else
        mov edi, count
    end if
    mov eax, 284
    syscall
}
