# set_robust_list

Syscall **273** · kernel `sys_set_robust_list` · source [`srcs/273.inc`](../../../srcs/273.inc)

```text
set_robust_list head, len
```

Sets the robust futex list of the thread.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `head` | `rdi` | pointer | `struct robust_list_head *` |
| `len` | `rsi` | value | `size_t` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    set_robust_list p_head, 64
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_head rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_head
    mov rbp, 64
    set_robust_list rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_head rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    set_robust_list 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_head rb 256
```
