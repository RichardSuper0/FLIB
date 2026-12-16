# FLIB technical reference

Version **1.0.0**. This page explains how the library generates code. The syscall list is in [syscalls/documentation.md](syscalls/documentation.md).

## Calling convention

Arguments use the Linux x86-64 syscall ABI:

| Argument | 1 | 2 | 3 | 4 | 5 | 6 |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| 64-bit register | `rdi` | `rsi` | `rdx` | `r10` | `r8` | `r9` |
| 32-bit register | `edi` | `esi` | `edx` | `r10d` | `r8d` | `r9d` |

- The 4th argument is always `r10`, never `rcx`.
- The syscall number goes in `rax`, and the result comes back in `rax`. A result from `-4095` to `-1` is `-errno`.
- The kernel destroys `rax`, `rcx` and `r11`. Every other register keeps its value.
- An omitted argument and the literal `0` both load zero.

Arguments are loaded in order, `rdi`, `rsi`, `rdx`, `r10`, `r8`, `r9`. The number in `rax` is always loaded last, so `rax` can be passed as an argument.

## Argument kinds

- **value** (`fd`, `length`, `flags`, ...) accepts a constant, a label, or a register.
- **pointer** (`buf`, `path`, ...) accepts a label, an address constant, or a register.

The kind only affects which encodings are considered. A pointer never uses the small-immediate forms.

## Encoding rules

For each argument, FLIB tries these forms in order and stops at the first one that applies:

| # | Case | Instruction | Bytes (`rax`..`rdi`) | Bytes (`r8`..`r15`) |
| :--- | :--- | :--- | :--- | :--- |
| 1 | Argument already is the target register | nothing | 0 | 0 |
| 2 | Omitted, or the literal `0` | `xors reg32` | 2 | 3 |
| 3 | 64-bit register | `mov reg64, reg64` | 3 | 3 |
| 4 | Constant the register already holds (tracker) | nothing | 0 | 0 |
| 5 | Value from `-128` to `127` | `push imm8` / `pop reg64` | 3 | 4 |
| 6 | Negative from `-129` to `-0x80000000` | `mov reg64, imm32` (sign-extended) | 7 | 7 |
| 7 | Other constant or label, from `128` to `0xFFFFFFFF` | `mov reg32, imm32` (zero-extended) | 5 | 6 |
| 8 | Value below `-0x80000000` or above `0xFFFFFFFF` | `mov reg64, imm64` | 10 | 10 |
| 9 | 32-bit register | `mov reg32, reg32` | 2 | 3 |

Pointers skip the small-immediate rules (5 and 6): they use the forms 1, 2, 3, 4, 7 and 8.

Two details matter when you read the output:

- Negative values must not use the 32-bit form. `mov edi, -1000` gives `0x00000000FFFFFC18`, which is wrong. FLIB uses the 64-bit form for negatives below `-128`.
- The `r8`..`r15` registers cost one extra byte only where there is no `REX.W` prefix already: `xors`, `push/pop` and the 32-bit `mov` forms. A 64-bit `mov` already carries `REX.W`, so it costs the same.

Verified examples:

```fasm
close 0          ; xor edi,edi                 2 bytes
close 5          ; push 5 / pop rdi            3 bytes
close 4096       ; mov edi,4096                5 bytes
close -200       ; mov rdi,-200                7 bytes
close 0x100000000; movabs rdi,0x100000000      10 bytes
close rbx        ; mov rdi,rbx                 3 bytes
prctl 1,2,3,4,0  ; ... xor r8d,r8d            3 bytes for r8
```

## Syscall number

The number goes in `rax`, loaded last:

| Number | Instruction | Bytes |
| :--- | :--- | :--- |
| `0` | `xors eax` | 2 |
| `1` to `127` | `push n` / `pop rax` | 3 |
| `128` to `255` | `xors eax` / `mov al, n` | 4 |
| `256` and above | `mov eax, n` | 5 |

`rax` is destroyed by the return value of every syscall, so the number is always loaded again. The tracker never skips it.

## The value tracker

FLIB remembers the constant that each argument register holds. When a later macro needs the same constant in the same register, the load is skipped. Two `print 1, msg, 5` in a row load `rdi`, `rsi` and `rdx` only once: the second call costs `push 1 / pop rax / syscall`, which is 5 bytes.

A register stops being known when:

- a hooked instruction writes it (`mov`, `add`, `xor`, `lea`, `shl`, ...);
- a hookz instruction runs (`mul`, `xchg`, `cpuid`, `call`, `jmp`, conditional jumps, string instructions, ...), which forgets every register;
- `zreset` is called;
- a syscall runs: only `eax`, `ecx` and `r11d` are forgotten, because the kernel destroys them.

### The one rule: `zreset` after labels

The tracker follows the **source text**, not the control flow. It cannot see labels. After every label that is reached both by falling through and by a jump, call `zreset`:

```fasm
next:
    zreset
    read rbx, buf, 4096
    print 1, buf, rax
    jmp next
```

Without `zreset`, a load right after the label can be skipped even though another path changed the register. The program then runs with the wrong value and gives no error.

After `jmp`, `ret` and `call` no `zreset` is needed, because those instructions already forget every register.

If you use an instruction that FLIB does not hook and that writes a general register used as an argument (for example `rdrand`, or `pextrq` into a general register), call `zreset` after it.

## Utilities (`srcs/utils.inc`)

| Name | Purpose |
| :--- | :--- |
| `rregs` | List of the sixteen 64-bit registers, for `if arg in <rregs>`. |
| `pp val, reg` | `push val` / `pop reg`. Three bytes for a value from `-128` to `127`. |
| `xors reg32` | `xor reg32, reg32` unless the register is already known to be zero. |
| `zreset` | Forgets every known register value. |
| `syscall` | Executes `syscall` and forgets `eax`, `ecx` and `r11d`. |

The instructions that write a register (`mov`, `add`, `lea`, `shl`, `cmovcc`, `setcc`, ...) and the instructions with side effects (`mul`, `div`, `xchg`, `cpuid`, `rep`, `call`, `jmp`, ...) are redefined as macros with the same name. The macro records what changed and then emits the real instruction. Those redefinitions are internal and are not meant to be called directly.

## Rules and limits

- **Argument order.** A value that lives in an argument register already overwritten by an earlier argument is lost. `open rsi, rdi` loads `rdi` from `rsi` first, which destroys the `rdi` value the second argument needs. Keep values in `rbx`, `rbp`, `r12`..`r15` or `rax`.
- **Stack addresses.** Pointer arguments take labels or registers. Load a stack address first with `lea rsi, [rsp+8]`.
- **Labels.** Pointer labels are loaded with a 32-bit `mov`. This is correct for a static executable below 4 GiB, and not for PIE or shared objects.
- **Vectored macros.** `readv`, `printv`, and `read` or `print` with extra pairs leave their `iovec` array on the stack. Save and restore `rsp` in loops: `mov rbp, rsp` before, `mov rsp, rbp` after.
- **Reserved names.** Do not use syscall names, the helpers in `utils.inc`, or FASM words (`st`, `ss`, `data`, `file`, `entry`, `lock`, `on`, `stack`, `ptr`) as labels or variables.
- **Renamed macros.** `sys_pause` (34), `sys_times` (100) and `sys_setns` (308) carry the `sys_` prefix, because their plain names are x86 instructions or FASM directives.
- **Exit codes.** Only the low 8 bits of the code are seen by the parent process.
- **Assembler memory.** Including `std.inc` takes about 1.15 MB. Each macro call takes about 10 to 20 KB. The default limit of FASM is 16 MB; raise it with `fasm -m 65536` for very large programs.
- **Assembler passes.** A program needs 2 or 3 passes. Forward references to labels or constants cause the extra pass. `std.inc` alone needs 1.
