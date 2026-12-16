# adjtimex

Syscall **159** · kernel `sys_adjtimex` · source [`srcs/159.inc`](../../../srcs/159.inc)

```text
adjtimex txc_p
```

Tunes the kernel clock.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `txc_p` | `rdi` | pointer | `struct __kernel_timex *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    adjtimex p_txc_p
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_txc_p rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_txc_p
    adjtimex rbx
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_txc_p rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    adjtimex 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_txc_p rb 256
```
