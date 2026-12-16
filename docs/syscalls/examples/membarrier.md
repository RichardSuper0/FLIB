# membarrier

Syscall **324** · kernel `sys_membarrier` · source [`srcs/324.inc`](../../../srcs/324.inc)

```text
membarrier cmd, flags, cpu_id
```

Issues memory barriers on a set of threads.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `cmd` | `rdi` | value | `int` |
| `flags` | `rsi` | value | `unsigned int` |
| `cpu_id` | `rdx` | value | `int` |

**Returns:** `rax` = result, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    membarrier 0, 0, 4096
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
    mov rbp, 0
    mov r12, 4096
    membarrier rbx, rbp, r12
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
    membarrier 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
