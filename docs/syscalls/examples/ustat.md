# ustat

Syscall **136** · kernel `sys_ustat` · source [`srcs/136.inc`](../../../srcs/136.inc)

```text
ustat dev, ubuf
```

Gets filesystem statistics by device (obsolete).

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `dev` | `rdi` | value | `unsigned` |
| `ubuf` | `rsi` | pointer | `struct ustat *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    ustat 1, p_ubuf
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ubuf rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_ubuf
    ustat rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ubuf rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    ustat 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ubuf rb 256
```
