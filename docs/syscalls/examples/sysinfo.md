# sysinfo

Syscall **99** · kernel `sys_sysinfo` · source [`srcs/99.inc`](../../../srcs/99.inc)

```text
sysinfo info
```

Gets system statistics.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `info` | `rdi` | pointer | `struct sysinfo` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sysinfo p_info
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_info rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_info
    sysinfo rbx
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_info rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sysinfo 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_info rb 256
```
