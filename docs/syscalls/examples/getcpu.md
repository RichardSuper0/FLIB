# getcpu

Syscall **309** · kernel `sys_getcpu` · source [`srcs/309.inc`](../../../srcs/309.inc)

```text
getcpu cpu, node, cache
```

Gets the CPU and NUMA node of the caller.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `cpu` | `rdi` | pointer | `unsigned *` |
| `node` | `rsi` | pointer | `unsigned *` |
| `cache` | `rdx` | pointer | `void *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getcpu p_cpu, p_node, p_cache
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_cpu rb 256
p_node rb 256
p_cache rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_cpu
    mov rbp, p_node
    mov r12, p_cache
    getcpu rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_cpu rb 256
p_node rb 256
p_cache rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getcpu 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_cpu rb 256
p_node rb 256
p_cache rb 256
```
