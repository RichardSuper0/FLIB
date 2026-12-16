# sigaltstack

Syscall **131** · kernel `sys_sigaltstack` · source [`srcs/131.inc`](../../../srcs/131.inc)

```text
sigaltstack uss, uoss
```

Sets or gets the alternate signal stack.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `uss` | `rdi` | pointer | new `stack_t`, `0` = query |
| `uoss` | `rsi` | pointer | old `stack_t`, `0` = ignore |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sigaltstack p_uss, p_uoss
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uss rb 256
p_uoss rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_uss
    mov rbp, p_uoss
    sigaltstack rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uss rb 256
p_uoss rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sigaltstack 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uss rb 256
p_uoss rb 256
```
