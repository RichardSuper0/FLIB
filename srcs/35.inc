macro nanosleep req, rem {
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
    if rem eq rsi
    else if rem eq | rem eq 0
        xors esi
    else if rem in <rregs>
        mov rsi, rem
    else if rem eqtype 0 & _k_esi = _ep & _v_esi = rem
    else if rem eqtype 0
        mov esi, rem
        _kv esi, rem
    else
        mov esi, rem
    end if
    pp 35, rax
    syscall
}
