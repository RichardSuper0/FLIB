# sys_times

Syscall **100** · kernel `sys_sys_times` · source [`srcs/100.inc`](../../../srcs/100.inc)

```text
sys_times tbuf
```

Gets process times.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `tbuf` | `rdi` | pointer | `struct tms`, `0` = ignore |

**Returns:** `rax` = elapsed clock ticks, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sys_times p_tbuf
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tbuf rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_tbuf
    sys_times rbx
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tbuf rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sys_times 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tbuf rb 256
```
