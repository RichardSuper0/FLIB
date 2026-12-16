# settimeofday

Syscall **164** · kernel `sys_settimeofday` · source [`srcs/164.inc`](../../../srcs/164.inc)

```text
settimeofday tv, tz
```

Sets the time of day.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `tv` | `rdi` | pointer | `struct __kernel_old_timeval *` |
| `tz` | `rsi` | pointer | `struct timezone *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    settimeofday p_tv, p_tz
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tv rb 256
p_tz rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_tv
    mov rbp, p_tz
    settimeofday rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tv rb 256
p_tz rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    settimeofday 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tv rb 256
p_tz rb 256
```
