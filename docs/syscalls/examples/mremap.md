# mremap

Syscall **25** · kernel `sys_mremap` · source [`srcs/25.inc`](../../../srcs/25.inc)

```text
mremap addr, old_len, new_len, flags, new_addr
```

Resizes or moves a mapping.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `addr` | `rdi` | pointer | old address |
| `old_len` | `rsi` | value | old length |
| `new_len` | `rdx` | value | new length |
| `flags` | `r10` | value | `1` MAYMOVE, `2` FIXED |
| `new_addr` | `r8` | pointer | target address with `MREMAP_FIXED` |

**Returns:** `rax` = new address, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mremap p_addr, 64, 4096, 0, p_new_addr
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
p_new_addr db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_addr
    mov rbp, 64
    mov r12, 4096
    mov r13, 0
    mov r14, p_new_addr
    mremap rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
p_new_addr db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mremap 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
p_new_addr db '/tmp/flib_example', 0
```
