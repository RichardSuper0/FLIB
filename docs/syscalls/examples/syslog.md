# syslog

Syscall **103** · kernel `sys_syslog` · source [`srcs/103.inc`](../../../srcs/103.inc)

```text
syslog type, buf, len
```

Reads the kernel log.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `type` | `rdi` | value | action, `3` = read all, `10` = buffer size |
| `buf` | `rsi` | pointer | buffer |
| `len` | `rdx` | value | length |

**Returns:** `rax` = number of bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    syslog 1, p_buf, 64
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
    mov rbx, 1
    mov rbp, p_buf
    mov r12, 64
    syslog rbx, rbp, r12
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
    syslog 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_buf rb 256
```
