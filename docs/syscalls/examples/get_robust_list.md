# get_robust_list

Syscall **274** · kernel `sys_get_robust_list` · source [`srcs/274.inc`](../../../srcs/274.inc)

```text
get_robust_list pid, head_ptr, len_ptr
```

Gets the robust futex list of a thread.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `pid` | `rdi` | value | `int` |
| `head_ptr` | `rsi` | pointer | `struct robust_list_head * *` |
| `len_ptr` | `rdx` | pointer | `size_t *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    get_robust_list 0, p_head_ptr, p_len_ptr
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_head_ptr rb 256
p_len_ptr rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 0
    mov rbp, p_head_ptr
    mov r12, p_len_ptr
    get_robust_list rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_head_ptr rb 256
p_len_ptr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    get_robust_list 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_head_ptr rb 256
p_len_ptr rb 256
```
