macro lchown file, user, group {
    if file eq rdi
    else if file eq | file eq 0
        xors edi
    else if file in <rregs>
        mov rdi, file
    else
        mov edi, file
    end if
    if user eq rsi
    else if user eq | user eq 0
        xors esi
    else if user in <rregs>
        mov rsi, user
    else if user eqtype 0 & user >= -128 & user <= 127
        pp user, rsi
    else if user eqtype 0 & (user < 0 | user > 0FFFFFFFFh)
        mov rsi, user
    else
        mov esi, user
    end if
    if group eq rdx
    else if group eq | group eq 0
        xors edx
    else if group in <rregs>
        mov rdx, group
    else if group eqtype 0 & group >= -128 & group <= 127
        pp group, rdx
    else if group eqtype 0 & (group < 0 | group > 0FFFFFFFFh)
        mov rdx, group
    else
        mov edx, group
    end if
    pp 94, rax
    syscall
}
