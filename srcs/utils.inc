if ~ defined FLIB_OPT
    FLIB_OPT equ SIZE
end if

_ep = 1
_pend_push = 0
_pend_val  = 0

macro _map k, [a] {
    forward
        define _m_#a _k_#k
        define _mv_#a _v_#k
        define _mr_#a k
}

macro _dirty reg {
    if defined _m_#reg
        _m_#reg = 0
    end if
}

macro _flush_push {
    if _pend_push = 1
        push _pend_val
        _pend_push = 0
    end if
}

macro zreset {
    _flush_push
    _ep = _ep + 1
}

macro _kv r32, val {
    _k_#r32 = _ep
    _v_#r32 = val
}

macro xors r32 {
    _flush_push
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
        if (op eq push) & (dst eqtype 0) & (dst >= -128) & (dst <= 127)
            _flush_push
            _pend_push = 1
            _pend_val  = dst
        else if (op eq pop) & (_pend_push = 1)
            _pend_push = 0
            if (defined _m_#dst) & (_m_#dst = _ep) & (_mv_#dst = _pend_val)
            else if (defined _m_#dst) & (_m_#dst = _ep) & (_mv_#dst = (_pend_val - 1))
                inc _mr_#dst
                _mv_#dst = _pend_val
            else if (defined _m_#dst) & (_m_#dst = _ep) & (_mv_#dst = (_pend_val + 1))
                dec _mr_#dst
                _mv_#dst = _pend_val
            else if (FLIB_OPT eq SPEED) & (defined _m_#dst) & (_pend_val >= 0)
                mov _mr_#dst, _pend_val
                _m_#dst  = _ep
                _mv_#dst = _pend_val
            else
                push _pend_val
                pop dst
                if defined _m_#dst
                    _m_#dst  = _ep
                    _mv_#dst = _pend_val
                end if
            end if
        else
            _flush_push
            if (op eq mov) & (defined _m_#dst) & (src eqtype 0)
                if (src = 0)
                    if (_m_#dst <> _ep) | (_mv_#dst <> 0)
                        xor _mr_#dst, _mr_#dst
                        _m_#dst  = _ep
                        _mv_#dst = 0
                    end if
                else if (_mr_#dst eq dst)
                    if (_m_#dst = _ep) & (_mv_#dst = src)
                    else if (_m_#dst = _ep) & (_mv_#dst = (src - 1))
                        inc dst
                        _mv_#dst = src
                    else if (_m_#dst = _ep) & (_mv_#dst = (src + 1))
                        dec dst
                        _mv_#dst = src
                    else
                        mov dst, src
                        _m_#dst  = _ep
                        _mv_#dst = src
                    end if
                else
                    if (_m_#dst = _ep) & (_mv_#dst = src) & (src >= 0) & (src <= 0xFFFFFFFF)
                    else if (_m_#dst = _ep) & (_mv_#dst = (src - 1)) & (src > 0) & (src <= 0xFFFFFFFF)
                        inc _mr_#dst
                        _mv_#dst = src
                    else if (_m_#dst = _ep) & (_mv_#dst = (src + 1)) & (src >= 0) & (src < 0xFFFFFFFF)
                        dec _mr_#dst
                        _mv_#dst = src
                    else if (FLIB_OPT eq SIZE) & (dst in <rax,rcx,rdx,rbx,rsp,rbp,rsi,rdi>) & (src >= -128) & (src <= 127)
                        push src
                        pop dst
                        _m_#dst  = _ep
                        _mv_#dst = src
                    else
                        mov dst, src
                        if (src >= 0) & (src <= 0xFFFFFFFF)
                            _m_#dst  = _ep
                            _mv_#dst = src
                        else
                            _m_#dst  = 0
                        end if
                    end if
                end if
            else if (op eq inc) & (defined _m_#dst) & (_mr_#dst eq dst) & (_m_#dst = _ep)
                _mv_#dst = _mv_#dst + 1
                op dst
            else if (op eq dec) & (defined _m_#dst) & (_mr_#dst eq dst) & (_m_#dst = _ep)
                _mv_#dst = _mv_#dst - 1
                op dst
            else
                _dirty dst
                if src eq
                    op dst
                else
                    op dst, src
                end if
            end if
        end if
    \}
}

macro _hookz op {
    macro op p& \{
        zreset
        op p
    \}
}

macro reassign old_name, new_name {
    macro new_name [args] \{
        common
            if args eq
                old_name
            else
                old_name args
            end if
    \}
}

irp r, eax,ebx,ecx,edx,esi,edi,ebp,esp,r8d,r9d,r10d,r11d,r12d,r13d,r14d,r15d {
    _k_#r = 0
    _v_#r = 0
}

_map eax,  rax,eax,ax,al,ah
_map ebx,  rbx,ebx,bx,bl,bh
_map ecx,  rcx,ecx,cx,cl,ch
_map edx,  rdx,edx,dx,dl,dh
_map esi,  rsi,esi,si,sil
_map edi,  rdi,edi,di,dil
_map ebp,  rbp,ebp,bp,bpl
_map esp,  rsp,esp,sp,spl
_map r8d,  r8,r8d,r8w,r8b
_map r9d,  r9,r9d,r9w,r9b
_map r10d, r10,r10d,r10w,r10b
_map r11d, r11,r11d,r11w,r11b
_map r12d, r12,r12d,r12w,r12b
_map r13d, r13,r13d,r13w,r13b
_map r14d, r14,r14d,r14w,r14b
_map r15d, r15,r15d,r15w,r15b

irp op, push,pop,mov,movzx,movsx,movsxd,lea,add,sub,adc,sbb,xor,or,and,inc,dec,neg,not,shl,shr,sal,sar,rol,ror,rcl,rcr,shld,shrd,bswap,bsf,bsr,popcnt,lzcnt,tzcnt,bts,btr,btc,cmove,cmovne,cmovz,cmovnz,cmova,cmovae,cmovb,cmovbe,cmovg,cmovge,cmovl,cmovle,cmovs,cmovns,cmovc,cmovnc,sete,setne,setz,setnz,seta,setae,setb,setbe,setg,setge,setl,setle,sets,setns,setc,setnc {
    _hook op
}

irp op, syscall,mul,imul,div,idiv,xchg,xadd,cmpxchg,lock,cpuid,rdtsc,rdtscp,cqo,cdq,cdqe,cwde,rep,repe,repne,movsb,movsw,movsd,movsq,stosb,stosw,stosd,stosq,lodsb,lodsw,lodsd,lodsq,scasb,scasw,scasd,scasq,cmpsb,cmpsw,cmpsd,cmpsq,call,ret,jmp,je,jne,jz,jnz,jg,jl,jge,jle,ja,jb,jae,jbe,jc,jnc,js,jns,jo,jno,jp,jnp,jpe,jpo,jna,jnae,jnb,jnbe,jng,jnge,jnl,jnle,jrcxz,jecxz,loop,loope,loopne,loopz,loopnz {
    _hookz op
}
