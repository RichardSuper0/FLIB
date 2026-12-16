# gettimeofday

Syscall **96** · kernel `sys_gettimeofday` · source [`srcs/96.inc`](../../../srcs/96.inc)

```text
gettimeofday tv, tz
```

Gets the time of day.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `tv` | `rdi` | pointer | `struct timeval` |
| `tz` | `rsi` | pointer | timezone, `0` = ignore |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    gettimeofday p_tv, p_tz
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
    gettimeofday rbx, rbp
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
    gettimeofday 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tv rb 256
p_tz rb 256
```
