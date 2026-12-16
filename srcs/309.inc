macro getcpu cpu, node, cache {
    if cpu eq rdi
    else if cpu eq | cpu eq 0
        xors edi
    else if cpu in <rregs>
        mov rdi, cpu
    else if cpu eqtype 0 & _k_edi = _ep & _v_edi = cpu
    else if cpu eqtype 0
        mov edi, cpu
        _kv edi, cpu
    else
        mov edi, cpu
    end if
    if node eq rsi
    else if node eq | node eq 0
        xors esi
    else if node in <rregs>
        mov rsi, node
    else if node eqtype 0 & _k_esi = _ep & _v_esi = node
    else if node eqtype 0
        mov esi, node
        _kv esi, node
    else
        mov esi, node
    end if
    if cache eq rdx
    else if cache eq | cache eq 0
        xors edx
    else if cache in <rregs>
        mov rdx, cache
    else if cache eqtype 0 & _k_edx = _ep & _v_edx = cache
    else if cache eqtype 0
        mov edx, cache
        _kv edx, cache
    else
        mov edx, cache
    end if
    mov eax, 309
    syscall
}
