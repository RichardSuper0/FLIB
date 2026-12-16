macro rt_sigtimedwait uthese, uinfo, uts, sigsetsize {
    if uthese eq rdi
    else if uthese eq | uthese eq 0
        xors edi
    else if uthese in <rregs>
        mov rdi, uthese
    else if uthese eqtype 0 & _k_edi = _ep & _v_edi = uthese
    else if uthese eqtype 0
        mov edi, uthese
        _kv edi, uthese
    else
        mov edi, uthese
    end if
    if uinfo eq rsi
    else if uinfo eq | uinfo eq 0
        xors esi
    else if uinfo in <rregs>
        mov rsi, uinfo
    else if uinfo eqtype 0 & _k_esi = _ep & _v_esi = uinfo
    else if uinfo eqtype 0
        mov esi, uinfo
        _kv esi, uinfo
    else
        mov esi, uinfo
    end if
    if uts eq rdx
    else if uts eq | uts eq 0
        xors edx
    else if uts in <rregs>
        mov rdx, uts
    else if uts eqtype 0 & _k_edx = _ep & _v_edx = uts
    else if uts eqtype 0
        mov edx, uts
        _kv edx, uts
    else
        mov edx, uts
    end if
    if sigsetsize eq r10
    else if sigsetsize eq | sigsetsize eq 0
        xors r10d
    else if sigsetsize in <rregs>
        mov r10, sigsetsize
    else if sigsetsize eqtype 0 & _k_r10d = _ep & _v_r10d = sigsetsize
    else if sigsetsize eqtype 0 & sigsetsize >= -128 & sigsetsize <= 127
        pp sigsetsize, r10
        _kv r10d, sigsetsize
    else if sigsetsize eqtype 0 & (sigsetsize < 0 | sigsetsize > 0FFFFFFFFh)
        mov r10, sigsetsize
        _kv r10d, sigsetsize
    else if sigsetsize eqtype 0
        mov r10d, sigsetsize
        _kv r10d, sigsetsize
    else
        mov r10d, sigsetsize
    end if
    xors eax
    mov al, 128
    syscall
}
