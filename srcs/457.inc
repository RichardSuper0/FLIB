macro statmount req, buf, bufsize, flags {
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
    if buf eq rsi
    else if buf eq | buf eq 0
        xors esi
    else if buf in <rregs>
        mov rsi, buf
    else if buf eqtype 0 & _k_esi = _ep & _v_esi = buf
    else if buf eqtype 0
        mov esi, buf
        _kv esi, buf
    else
        mov esi, buf
    end if
    if bufsize eq rdx
    else if bufsize eq | bufsize eq 0
        xors edx
    else if bufsize in <rregs>
        mov rdx, bufsize
    else if bufsize eqtype 0 & _k_edx = _ep & _v_edx = bufsize
    else if bufsize eqtype 0 & bufsize >= -128 & bufsize <= 127
        pp bufsize, rdx
        _kv edx, bufsize
    else if bufsize eqtype 0 & (bufsize < 0 | bufsize > 0FFFFFFFFh)
        mov rdx, bufsize
        _kv edx, bufsize
    else if bufsize eqtype 0
        mov edx, bufsize
        _kv edx, bufsize
    else
        mov edx, bufsize
    end if
    if flags eq r10
    else if flags eq | flags eq 0
        xors r10d
    else if flags in <rregs>
        mov r10, flags
    else if flags eqtype 0 & _k_r10d = _ep & _v_r10d = flags
    else if flags eqtype 0 & flags >= -128 & flags <= 127
        pp flags, r10
        _kv r10d, flags
    else if flags eqtype 0 & (flags < 0 | flags > 0FFFFFFFFh)
        mov r10, flags
        _kv r10d, flags
    else if flags eqtype 0
        mov r10d, flags
        _kv r10d, flags
    else
        mov r10d, flags
    end if
    mov eax, 457
    syscall
}
