# FLIB Register Optimization Test

**This test evaluates FLIB's register optimization mechanism.**

**Test environment:** Termux, FASM 1.73.35, and QEMU x86-64.

What the test demonstrates

- The first "print" initializes the required registers.
- The second consecutive "print" reuses register values instead of unnecessarily loading them again.
- After "xor edx, edx" modifies "RDX", the third "print" reloads the required value into that register.
- The program executes successfully under QEMU and produces the expected output.

**Test :**
```
Welcome to Termux

Docs:       https://doc.termux.com
Community:  https://community.termux.com

Working with packages:
 - Search:  pkg search <query>
 - Install: pkg install <package>
 - Upgrade: pkg upgrade

Report issues at https://bugs.termux.com
~/FLIB $ ls
NOTICE  README.md  docs  srcs  std.inc  test.asm
~/FLIB $ cat test.asm && fasm test.asm test.elf && objdump -d -Mintel test.elf
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:

    print 1, msg, msg_len
    print 1, msg, msg_len

    xor edx, edx

    print 1, msg, msg_len

    exit

segment readable writeable

msg db 'Register Optimization Test', 10
msg_len = $ - msg
flat assembler  version 1.73.35  (16384 kilobytes memory, x64)
3 passes, 241 bytes.

test.elf:       file format elf64-x86-64

Disassembly of section PT_LOAD#0:

0000000000400000 <PT_LOAD#0>:
  400000: 7f 45                         jg      0x400047 <PT_LOAD#0+0x47>
  400002: 4c 46 02 01                   add     r8b, byte ptr [rcx]
  400006: 01 03                         add     dword ptr [rbx], eax
                ...
  400010: 02 00                         add     al, byte ptr [rax]
  400012: 3e 00 01                      add     byte ptr ds:[rcx], al
  400015: 00 00                         add     byte ptr [rax], al
  400017: 00 b0 00 40 00 00             add     byte ptr [rax + 0x4000], dh
  40001d: 00 00                         add     byte ptr [rax], al
  40001f: 00 40 00                      add     byte ptr [rax], al
                ...
  400032: 00 00                         add     byte ptr [rax], al
  400034: 40 00 38                      add     byte ptr [rax], dil
  400037: 00 02                         add     byte ptr [rdx], al
  400039: 00 40 00                      add     byte ptr [rax], al
  40003c: 00 00                         add     byte ptr [rax], al
  40003e: 00 00                         add     byte ptr [rax], al
  400040: 01 00                         add     dword ptr [rax], eax
  400042: 00 00                         add     byte ptr [rax], al
  400044: 05 00 00 00 00                add     eax, 0x0
                ...
  400051: 00 40 00                      add     byte ptr [rax], al
  400054: 00 00                         add     byte ptr [rax], al
  400056: 00 00                         add     byte ptr [rax], al
  400058: 00 00                         add     byte ptr [rax], al
  40005a: 40 00 00                      add     byte ptr [rax], al
  40005d: 00 00                         add     byte ptr [rax], al
  40005f: 00 d6                         add     dh, dl
  400061: 00 00                         add     byte ptr [rax], al
  400063: 00 00                         add     byte ptr [rax], al
  400065: 00 00                         add     byte ptr [rax], al
  400067: 00 d6                         add     dh, dl
                ...
  400071: 10 00                         adc     byte ptr [rax], al
  400073: 00 00                         add     byte ptr [rax], al
  400075: 00 00                         add     byte ptr [rax], al
  400077: 00 01                         add     byte ptr [rcx], al
  400079: 00 00                         add     byte ptr [rax], al
  40007b: 00 06                         add     byte ptr [rsi], al
  40007d: 00 00                         add     byte ptr [rax], al
  40007f: 00 d6                         add     dh, dl
  400081: 00 00                         add     byte ptr [rax], al
  400083: 00 00                         add     byte ptr [rax], al
  400085: 00 00                         add     byte ptr [rax], al
  400087: 00 d6                         add     dh, dl
  400089: 10 40 00                      adc     byte ptr [rax], al
  40008c: 00 00                         add     byte ptr [rax], al
  40008e: 00 00                         add     byte ptr [rax], al
  400090: d6                            <unknown>
  400091: 10 40 00                      adc     byte ptr [rax], al
  400094: 00 00                         add     byte ptr [rax], al
  400096: 00 00                         add     byte ptr [rax], al
  400098: 1b 00                         sbb     eax, dword ptr [rax]
  40009a: 00 00                         add     byte ptr [rax], al
  40009c: 00 00                         add     byte ptr [rax], al
  40009e: 00 00                         add     byte ptr [rax], al
  4000a0: 1b 00                         sbb     eax, dword ptr [rax]
  4000a2: 00 00                         add     byte ptr [rax], al
  4000a4: 00 00                         add     byte ptr [rax], al
  4000a6: 00 00                         add     byte ptr [rax], al
  4000a8: 00 10                         add     byte ptr [rax], dl
  4000aa: 00 00                         add     byte ptr [rax], al
  4000ac: 00 00                         add     byte ptr [rax], al
  4000ae: 00 00                         add     byte ptr [rax], al
  4000b0: 6a 01                         push    0x1
  4000b2: 5f                            pop     rdi
  4000b3: be d6 10 40 00                mov     esi, 0x4010d6
  4000b8: 6a 1b                         push    0x1b
  4000ba: 5a                            pop     rdx
  4000bb: 6a 01                         push    0x1
  4000bd: 58                            pop     rax
  4000be: 0f 05                         syscall
  4000c0: 6a 01                         push    0x1
  4000c2: 58                            pop     rax
  4000c3: 0f 05                         syscall
  4000c5: 31 d2                         xor     edx, edx
  4000c7: 6a 1b                         push    0x1b
  4000c9: 5a                            pop     rdx
  4000ca: 6a 01                         push    0x1
  4000cc: 58                            pop     rax
  4000cd: 0f 05                         syscall
  4000cf: 31 ff                         xor     edi, edi
  4000d1: 6a 3c                         push    0x3c
  4000d3: 58                            pop     rax
  4000d4: 0f 05                         syscall
~/FLIB $ qemu-x86_64 test.elf
Register Optimization Test
Register Optimization Test
Register Optimization Test
~/FLIB $
```
# Result

The disassembly provides concrete evidence that FLIB's register tracker can eliminate redundant register initialization in this test case while correctly accounting for an explicit register modification.

This demonstrates that FLIB's register optimization is functional in the tested scenario, providing practical evidence against claims that the optimization is merely theoretical or non-functional.

The test does not prove that every optimization case is correct, but it provides a reproducible example that can be independently inspected and verified.