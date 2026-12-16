macro shmget key, size, shmflg {
    if key eq rdi
    else if key eq | key eq 0
        xors edi
    else if key in <rregs>
        mov rdi, key
    else if key eqtype 0 & _k_edi = _ep & _v_edi = key
    else if key eqtype 0 & key >= -128 & key <= 127
        pp key, rdi
        _kv edi, key
    else if key eqtype 0 & (key < 0 | key > 0FFFFFFFFh)
        mov rdi, key
        _kv edi, key
    else if key eqtype 0
        mov edi, key
        _kv edi, key
    else
        mov edi, key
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
    if shmflg eq rdx
    else if shmflg eq | shmflg eq 0
        xors edx
    else if shmflg in <rregs>
        mov rdx, shmflg
    else if shmflg eqtype 0 & _k_edx = _ep & _v_edx = shmflg
    else if shmflg eqtype 0 & shmflg >= -128 & shmflg <= 127
        pp shmflg, rdx
        _kv edx, shmflg
    else if shmflg eqtype 0 & (shmflg < 0 | shmflg > 0FFFFFFFFh)
        mov rdx, shmflg
        _kv edx, shmflg
    else if shmflg eqtype 0
        mov edx, shmflg
        _kv edx, shmflg
    else
        mov edx, shmflg
    end if
    pp 29, rax
    syscall
}
