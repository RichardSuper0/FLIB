# move_pages

Syscall **279** · kernel `sys_move_pages` · source [`srcs/279.inc`](../../../srcs/279.inc)

```text
move_pages pid, nr_pages, pages, nodes, status, flags
```

Moves individual pages to other NUMA nodes.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `pid` | `rdi` | value | `pid_t` |
| `nr_pages` | `rsi` | value | `unsigned long` |
| `pages` | `rdx` | pointer | `const void * *` |
| `nodes` | `r10` | pointer | `const int *` |
| `status` | `r8` | pointer | `int *` |
| `flags` | `r9` | value | `int` |

**Returns:** `rax` = result, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    move_pages 0, 64, p_pages, p_nodes, p_status, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_pages rb 256
p_nodes rb 256
p_status rb 256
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
    mov r12, p_pages
    mov r13, p_nodes
    mov r14, p_status
    mov r15, 0
    move_pages rbx, rbp, r12, r13, r14, r15
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_pages rb 256
p_nodes rb 256
p_status rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    move_pages 0, 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_pages rb 256
p_nodes rb 256
p_status rb 256
```
