# getrusage

Syscall **98** · kernel `sys_getrusage` · source [`srcs/98.inc`](../../../srcs/98.inc)

```text
getrusage who, ru
```

Gets resource usage.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `who` | `rdi` | value | `0` SELF, `-1` CHILDREN |
| `ru` | `rsi` | pointer | `struct rusage` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getrusage 1, p_ru
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ru rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_ru
    getrusage rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ru rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getrusage 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ru rb 256
```
