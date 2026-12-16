define rregs rax,rbx,rcx,rdx,rsi,rdi,rbp,rsp,r8,r9,r10,r11,r12,r13,r14,r15

_ep = 1

irp r, eax,ebx,ecx,edx,esi,edi,ebp,esp,r8d,r9d,r10d,r11d,r12d,r13d,r14d,r15d {
    _k_#r = 0
    _v_#r = 0
}

macro _map k, [a] {
    forward
        define _m_#a _k_#k
}

_map eax, rax,eax,ax,al,ah
_map ebx, rbx,ebx,bx,bl,bh
_map ecx, rcx,ecx,cx,cl,ch
_map edx, rdx,edx,dx,dl,dh
_map esi, rsi,esi,si,sil
_map edi, rdi,edi,di,dil
_map ebp, rbp,ebp,bp,bpl
_map esp, rsp,esp,sp,spl
_map r8d, r8,r8d,r8w,r8b
_map r9d, r9,r9d,r9w,r9b
_map r10d, r10,r10d,r10w,r10b
_map r11d, r11,r11d,r11w,r11b
_map r12d, r12,r12d,r12w,r12b
_map r13d, r13,r13d,r13w,r13b
_map r14d, r14,r14d,r14w,r14b
_map r15d, r15,r15d,r15w,r15b

macro _dirty reg {
    if reg eqtype rax
        _m_#reg = 0
    end if
}

macro zreset {
    _ep = _ep + 1
}

macro _kv r32, val {
    _k_#r32 = _ep
    _v_#r32 = val
}

macro xors r32 {
    if _k_#r32 <> _ep | _v_#r32 <> 0
        xor r32, r32
        _kv r32, 0
    end if
}

macro pp v, r {
    push v
    pop r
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

macro _hookz op {
    macro op p& \{
        zreset
        op p
    \}
}

irp op, mov,movzx,movsx,movsxd,lea,add,sub,adc,sbb,xor,or,and,inc,dec,neg,not,shl,shr,sal,sar,rol,ror,rcl,rcr,shld,shrd,bswap,pop,bsf,bsr,popcnt,lzcnt,tzcnt,bts,btr,btc,cmove,cmovne,cmovz,cmovnz,cmova,cmovae,cmovb,cmovbe,cmovg,cmovge,cmovl,cmovle,cmovs,cmovns,cmovc,cmovnc,sete,setne,setz,setnz,seta,setae,setb,setbe,setg,setge,setl,setle,sets,setns,setc,setnc {
    _hook op
}

irp op, mul,imul,div,idiv,xchg,xadd,cmpxchg,lock,cpuid,rdtsc,rdtscp,cqo,cdq,cdqe,cwde,rep,repe,repne,movsb,movsw,movsd,movsq,stosb,stosw,stosd,stosq,lodsb,lodsw,lodsd,lodsq,scasb,scasw,scasd,scasq,cmpsb,cmpsw,cmpsd,cmpsq,call,ret,jmp,je,jne,jz,jnz,jg,jl,jge,jle,ja,jb,jae,jbe,jc,jnc,js,jns,jo,jno,jp,jnp,jpe,jpo,jna,jnae,jnb,jnbe,jng,jnge,jnl,jnle,jrcxz,jecxz,loop,loope,loopne,loopz,loopnz {
    _hookz op
}

macro syscall {
    _k_eax  = 0
    _k_ecx  = 0
    _k_r11d = 0
    syscall
}
