# sysfs

Syscall **139** · kernel `sys_sysfs` · source [`srcs/139.inc`](../../../srcs/139.inc)

```text
sysfs option, arg1, arg2
```

Gets filesystem type information.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `option` | `rdi` | value | `int` |
| `arg1` | `rsi` | value | `unsigned long` |
| `arg2` | `rdx` | value | `unsigned long` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sysfs 1, 64, 4096
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, 64
    mov r12, 4096
    sysfs rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sysfs 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
