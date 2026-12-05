define rregs rax,rbx,rcx,rdx,rsi,rdi,rbp,rsp,r8,r9,r10,r11,r12,r13,r14,r15

irp r, eax,ebx,ecx,edx,esi,edi,ebp,esp,r8d,r9d,r10d,r11d,r12d,r13d,r14d,r15d {
    _z_#r = 0
}

macro _set_reg_state reg, val {
    if reg in <rax,eax,ax,al,ah>
        _z_eax = val
    else if reg in <rbx,ebx,bx,bl,bh>
        _z_ebx = val
    else if reg in <rcx,ecx,cx,cl,ch>
        _z_ecx = val
    else if reg in <rdx,edx,dx,dl,dh>
        _z_edx = val
    else if reg in <rsi,esi,si,sil>
        _z_esi = val
    else if reg in <rdi,edi,di,dil>
        _z_edi = val
    else if reg in <rbp,ebp,bp,bpl>
        _z_ebp = val
    else if reg in <rsp,esp,sp,spl>
        _z_esp = val
    else if reg in <r8,r8d,r8w,r8b>
        _z_r8d = val
    else if reg in <r9,r9d,r9w,r9b>
        _z_r9d = val
    else if reg in <r10,r10d,r10w,r10b>
        _z_r10d = val
    else if reg in <r11,r11d,r11w,r11b>
        _z_r11d = val
    else if reg in <r12,r12d,r12w,r12b>
        _z_r12d = val
    else if reg in <r13,r13d,r13w,r13b>
        _z_r13d = val
    else if reg in <r14,r14d,r14w,r14b>
        _z_r14d = val
    else if reg in <r15,r15d,r15w,r15b>
        _z_r15d = val
    end if
}

macro _dirty reg {
    _set_reg_state reg, 0
}

macro _zero reg {
    ; Segna zero solo se si azzera l'intero registro a 32 o 64 bit (zero-extension automatica su x64)
    if reg in <rax,eax,rbx,ebx,rcx,ecx,rdx,edx,rsi,esi,rdi,edi,rbp,ebp,rsp,esp,r8,r8d,r9,r9d,r10,r10d,r11,r11d,r12,r12d,r13,r13d,r14,r14d,r15,r15d>
        _set_reg_state reg, 1
    else
        _set_reg_state reg, 0
    end if
}

macro zreset {
    _z_eax = 0
    _z_ebx = 0
    _z_ecx = 0
    _z_edx = 0
    _z_esi = 0
    _z_edi = 0
    _z_ebp = 0
    _z_esp = 0
    _z_r8d = 0
    _z_r9d = 0
    _z_r10d = 0
    _z_r11d = 0
    _z_r12d = 0
    _z_r13d = 0
    _z_r14d = 0
    _z_r15d = 0
}

; Usa 'lbl nome' al posto di 'nome:' per resettare lo stato ai target dei salti
macro lbl name {
    name:
    zreset
}

macro xors r32 {
    if _z_#r32 = 0
        xor r32, r32
        _z_#r32 = 1
    end if
}

macro pp v, r {
    push v
    pop r
    if v eq 0
        _zero r
    end if
}

macro _hook op {
    macro op dst, src& \{
        _dirty dst
        if src eq
            op dst
        else
            op dst, src
        end if
    \}
}

; Hook speciale per xor e sub: riconosce l'auto-azzeramento (es. xor eax, eax / sub rax, rax)
macro _hook_zeroable op {
    macro op dst, src& \{
        if dst eq src
            _zero dst
        else
            _dirty dst
        end if
        op dst, src
    \}
}

macro _hookz op {
    macro op p& \{
        zreset
        op p
    \}
}

irp op, xor,sub {
    _hook_zeroable op
}

irp op, mov,movzx,movsx,movsxd,lea,add,adc,sbb,or,and,inc,dec,neg,not,shl,shr,sal,sar,rol,ror,rcl,rcr,shld,shrd,bswap,pop,bsf,bsr,popcnt,lzcnt,tzcnt,bts,btr,btc,cmove,cmovne,cmovz,cmovnz,cmova,cmovae,cmovb,cmovbe,cmovg,cmovge,cmovl,cmovle,cmovs,cmovns,cmovc,cmovnc,sete,setne,setz,setnz,seta,setae,setb,setbe,setg,setge,setl,setle,sets,setns,setc,setnc {
    _hook op
}

irp op, mul,imul,div,idiv,xchg,xadd,cmpxchg,lock,cpuid,rdtsc,rdtscp,rdmsr,wrmsr,xgetbv,cqo,cdq,cdqe,cwde,rep,repe,repne,movsb,movsw,movsd,movsq,stosb,stosw,stosd,stosq,lodsb,lodsw,lodsd,lodsq,scasb,scasw,scasd,scasq,cmpsb,cmpsw,cmpsd,cmpsq,call,ret,jmp,je,jne,jz,jnz,jg,jl,jge,jle,ja,jb,jae,jbe,jc,jnc,js,jns,jo,jno,jp,jnp,jpe,jpo,jna,jnae,jnb,jnbe,jng,jnge,jnl,jnle,jrcxz,jecxz,loop,loope,loopne,loopz,loopnz,vzeroupper,vzeroall {
    _hookz op
}

macro syscall {
    _z_eax  = 0
    _z_ecx  = 0
    _z_r11d = 0
    syscall
}
