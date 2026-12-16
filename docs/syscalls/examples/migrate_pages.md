# migrate_pages

Syscall **256** · kernel `sys_migrate_pages` · source [`srcs/256.inc`](../../../srcs/256.inc)

```text
migrate_pages pid, maxnode, frm, dst
```

Moves the pages of a process to other NUMA nodes.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `pid` | `rdi` | value | `pid_t` |
| `maxnode` | `rsi` | value | `unsigned long` |
| `frm` | `rdx` | pointer | `const unsigned long *` |
| `dst` | `r10` | pointer | `const unsigned long *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    migrate_pages 0, 64, p_frm, p_dst
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_frm rb 256
p_dst rb 256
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
    mov r12, p_frm
    mov r13, p_dst
    migrate_pages rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_frm rb 256
p_dst rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    migrate_pages 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_frm rb 256
p_dst rb 256
```
