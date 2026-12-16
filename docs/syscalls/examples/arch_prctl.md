# arch_prctl

Syscall **158** · kernel `sys_arch_prctl` · source [`srcs/158.inc`](../../../srcs/158.inc)

```text
arch_prctl code, addr
```

Sets architecture-specific thread state.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `code` | `rdi` | value | `1002h` SET_FS, `1001h` SET_GS, `1003h` GET_FS |
| `addr` | `rsi` | value | address |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    arch_prctl 1, 64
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
    arch_prctl rbx, rbp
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
    arch_prctl 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
