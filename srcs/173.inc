macro ioperm frm, num, onoff {
    if frm eq rdi
    else if frm eq | frm eq 0
        xors edi
    else if frm in <rregs>
        mov rdi, frm
    else if frm eqtype 0 & _k_edi = _ep & _v_edi = frm
    else if frm eqtype 0 & frm >= -128 & frm <= 127
        pp frm, rdi
        _kv edi, frm
    else if frm eqtype 0 & (frm < 0 | frm > 0FFFFFFFFh)
        mov rdi, frm
        _kv edi, frm
    else if frm eqtype 0
        mov edi, frm
        _kv edi, frm
    else
        mov edi, frm
    end if
    if num eq rsi
    else if num eq | num eq 0
        xors esi
    else if num in <rregs>
        mov rsi, num
    else if num eqtype 0 & _k_esi = _ep & _v_esi = num
    else if num eqtype 0 & num >= -128 & num <= 127
        pp num, rsi
        _kv esi, num
    else if num eqtype 0 & (num < 0 | num > 0FFFFFFFFh)
        mov rsi, num
        _kv esi, num
    else if num eqtype 0
        mov esi, num
        _kv esi, num
    else
        mov esi, num
    end if
    if onoff eq rdx
    else if onoff eq | onoff eq 0
        xors edx
    else if onoff in <rregs>
        mov rdx, onoff
    else if onoff eqtype 0 & _k_edx = _ep & _v_edx = onoff
    else if onoff eqtype 0 & onoff >= -128 & onoff <= 127
        pp onoff, rdx
        _kv edx, onoff
    else if onoff eqtype 0 & (onoff < 0 | onoff > 0FFFFFFFFh)
        mov rdx, onoff
        _kv edx, onoff
    else if onoff eqtype 0
        mov edx, onoff
        _kv edx, onoff
    else
        mov edx, onoff
    end if
    xors eax
    mov al, 173
    syscall
}
