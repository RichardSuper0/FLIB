macro pselect6 n, inp, outp, exp, tsp, sig {
    if n eq rdi
    else if n eq | n eq 0
        xors edi
    else if n in <rregs>
        mov rdi, n
    else if n eqtype 0 & _k_edi = _ep & _v_edi = n
    else if n eqtype 0 & n >= -128 & n <= 127
        pp n, rdi
        _kv edi, n
    else if n eqtype 0 & (n < 0 | n > 0FFFFFFFFh)
        mov rdi, n
        _kv edi, n
    else if n eqtype 0
        mov edi, n
        _kv edi, n
    else
        mov edi, n
    end if
    if inp eq rsi
    else if inp eq | inp eq 0
        xors esi
    else if inp in <rregs>
        mov rsi, inp
    else if inp eqtype 0 & _k_esi = _ep & _v_esi = inp
    else if inp eqtype 0
        mov esi, inp
        _kv esi, inp
    else
        mov esi, inp
    end if
    if outp eq rdx
    else if outp eq | outp eq 0
        xors edx
    else if outp in <rregs>
        mov rdx, outp
    else if outp eqtype 0 & _k_edx = _ep & _v_edx = outp
    else if outp eqtype 0
        mov edx, outp
        _kv edx, outp
    else
        mov edx, outp
    end if
    if exp eq r10
    else if exp eq | exp eq 0
        xors r10d
    else if exp in <rregs>
        mov r10, exp
    else if exp eqtype 0 & _k_r10d = _ep & _v_r10d = exp
    else if exp eqtype 0
        mov r10d, exp
        _kv r10d, exp
    else
        mov r10d, exp
    end if
    if tsp eq r8
    else if tsp eq | tsp eq 0
        xors r8d
    else if tsp in <rregs>
        mov r8, tsp
    else if tsp eqtype 0 & _k_r8d = _ep & _v_r8d = tsp
    else if tsp eqtype 0
        mov r8d, tsp
        _kv r8d, tsp
    else
        mov r8d, tsp
    end if
    if sig eq r9
    else if sig eq | sig eq 0
        xors r9d
    else if sig in <rregs>
        mov r9, sig
    else if sig eqtype 0 & _k_r9d = _ep & _v_r9d = sig
    else if sig eqtype 0
        mov r9d, sig
        _kv r9d, sig
    else
        mov r9d, sig
    end if
    mov eax, 270
    syscall
}
