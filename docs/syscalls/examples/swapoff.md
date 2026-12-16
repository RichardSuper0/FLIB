# swapoff

Syscall **168** · kernel `sys_swapoff` · source [`srcs/168.inc`](../../../srcs/168.inc)

```text
swapoff specialfile
```

Stops swapping to a file or device.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `specialfile` | `rdi` | pointer | `const char *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    swapoff p_specialfile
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
    swapoff rbx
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
    swapoff 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_specialfile db '/tmp/flib_example', 0
```
