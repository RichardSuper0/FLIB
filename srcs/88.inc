macro symlink target, linkpath {
    if target eq rdi
    else if target eq | target eq 0
        xors edi
    else if target in <rregs>
        mov rdi, target
    else if target eqtype 0 & _k_edi = _ep & _v_edi = target
    else if target eqtype 0
        mov edi, target
        _kv edi, target
    else
        mov edi, target
    end if
    if linkpath eq rsi
    else if linkpath eq | linkpath eq 0
        xors esi
    else if linkpath in <rregs>
        mov rsi, linkpath
    else if linkpath eqtype 0 & _k_esi = _ep & _v_esi = linkpath
    else if linkpath eqtype 0
        mov esi, linkpath
        _kv esi, linkpath
    else
        mov esi, linkpath
    end if
    pp 88, rax
    syscall
}
