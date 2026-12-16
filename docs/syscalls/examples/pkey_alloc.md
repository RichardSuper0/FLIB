# pkey_alloc

Syscall **330** · kernel `sys_pkey_alloc` · source [`srcs/330.inc`](../../../srcs/330.inc)

```text
pkey_alloc flags, init_val
```

Allocates a protection key.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `flags` | `rdi` | value | `unsigned long` |
| `init_val` | `rsi` | value | `unsigned long` |

**Returns:** `rax` = protection key, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    pkey_alloc 0, 64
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
    mov rbx, 0
    mov rbp, 64
    pkey_alloc rbx, rbp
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
    pkey_alloc 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
