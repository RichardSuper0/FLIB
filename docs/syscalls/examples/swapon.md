# swapon

Syscall **167** · kernel `sys_swapon` · source [`srcs/167.inc`](../../../srcs/167.inc)

```text
swapon specialfile, swap_flags
```

Starts swapping to a file or device.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `specialfile` | `rdi` | pointer | `const char *` |
| `swap_flags` | `rsi` | value | `int` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    swapon p_specialfile, 64
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_specialfile db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_specialfile
    mov rbp, 64
    swapon rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_specialfile db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    swapon 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_specialfile db '/tmp/flib_example', 0
```
