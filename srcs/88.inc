macro symlink target, linkpath {
    if target eq rdi
    else if target eq | target eq 0
        xors edi
    else if target in <rregs>
        mov rdi, target
    else
        mov edi, target
    end if
    if linkpath eq rsi
    else if linkpath eq | linkpath eq 0
        xors esi
    else if linkpath in <rregs>
        mov rsi, linkpath
    else
        mov esi, linkpath
    end if
    pp 88, rax
    syscall
}
