define rregs rax,rbx,rcx,rdx,rsi,rdi,rbp,rsp,r8,r9,r10,r11,r12,r13,r14,r15

; Inizializza tutti i flag a 0 (nessun reset avvenuto / tutti da azzerare)
irp r, eax,ebx,ecx,edx,esi,edi,ebp,esp,r8d,r9d,r10d,r11d,r12d,r13d,r14d,r15d {
    _z_#r = 0
}

; Segna un registro come "sporco/usato" dopo il reset
macro dirty r32 {
    _z_#r32 = 0
}

; Resetta tutti i flag (da chiamare sui salti/label)
macro zreset {
    irp r, eax,ebx,ecx,edx,esi,edi,ebp,esp,r8d,r9d,r10d,r11d,r12d,r13d,r14d,r15d \{
        _z_#r = 0
    \}
}

; Azzera il registro SOLO se non era già stato azzerato o se è stato usato dopo
macro xors r32 {
    if _z_#r32 = 0
        xor r32, r32
        _z_#r32 = 1
    end if
}

; pp segna anche il registro di destinazione come usato (dirty)
macro pp v, r {
    push v
    pop r
    if r eq rax
        dirty eax
    else if r eq rdi
        dirty edi
    else if r eq rsi
        dirty esi
    else if r eq rdx
        dirty edx
    else if r eq rcx
        dirty ecx
    else if r eq rbx
        dirty ebx
    end if
}
