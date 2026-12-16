macro shmdt shmaddr {
    if shmaddr eq rdi
    else if shmaddr eq | shmaddr eq 0
        xors edi
    else if shmaddr in <rregs>
        mov rdi, shmaddr
    else if shmaddr eqtype 0 & _k_edi = _ep & _v_edi = shmaddr
    else if shmaddr eqtype 0
        mov edi, shmaddr
        _kv edi, shmaddr
    else
        mov edi, shmaddr
    end if
    pp 67, rax
    syscall
}
