# getrandom

Syscall **318** · kernel `sys_getrandom` · source [`srcs/318.inc`](../../../srcs/318.inc)

```text
getrandom buf, count, flags
```

Gets random bytes.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `buf` | `rdi` | pointer | destination |
| `count` | `rsi` | value | bytes |
| `flags` | `rdx` | value | `1` NONBLOCK, `2` RANDOM |

**Returns:** `rax` = number of bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getrandom p_buf, 64, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_buf rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_buf
    mov rbp, 64
    mov r12, 0
    getrandom rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_buf rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getrandom 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_buf rb 256
```
