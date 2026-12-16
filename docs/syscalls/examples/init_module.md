# init_module

Syscall **175** · kernel `sys_init_module` · source [`srcs/175.inc`](../../../srcs/175.inc)

```text
init_module umod, len, uargs
```

Loads a kernel module from memory.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `umod` | `rdi` | pointer | `void *` |
| `len` | `rsi` | value | `unsigned long` |
| `uargs` | `rdx` | pointer | `const char *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    init_module p_umod, 64, p_uargs
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_umod rb 256
p_uargs rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_umod
    mov rbp, 64
    mov r12, p_uargs
    init_module rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_umod rb 256
p_uargs rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    init_module 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_umod rb 256
p_uargs rb 256
```
