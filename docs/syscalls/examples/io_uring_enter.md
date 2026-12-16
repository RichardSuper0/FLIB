# io_uring_enter

Syscall **426** · kernel `sys_io_uring_enter` · source [`srcs/426.inc`](../../../srcs/426.inc)

```text
io_uring_enter fd, to_submit, min_complete, flags, sig, sigsz
```

Submits and waits for io_uring work.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | ring descriptor |
| `to_submit` | `rsi` | value | entries to submit |
| `min_complete` | `rdx` | value | completions to wait for |
| `flags` | `r10` | value | `1` GETEVENTS |
| `sig` | `r8` | pointer | signal mask, `0` = none |
| `sigsz` | `r9` | value | mask size |

**Returns:** `rax` = number of bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    io_uring_enter 3, 64, 4096, 0, p_sig, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_sig rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 3
    mov rbp, 64
    mov r12, 4096
    mov r13, 0
    mov r14, p_sig
    mov r15, 0
    io_uring_enter rbx, rbp, r12, r13, r14, r15
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_sig rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    io_uring_enter 0, 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_sig rb 256
```
