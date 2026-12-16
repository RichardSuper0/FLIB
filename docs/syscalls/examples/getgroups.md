# getgroups

Syscall **115** · kernel `sys_getgroups` · source [`srcs/115.inc`](../../../srcs/115.inc)

```text
getgroups gidsetsize, grouplist
```

Gets the supplementary group list.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `gidsetsize` | `rdi` | value | `int` |
| `grouplist` | `rsi` | pointer | `gid_t *` |

**Returns:** `rax` = number of items or bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getgroups 1, p_grouplist
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_grouplist rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_grouplist
    getgroups rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_grouplist rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getgroups 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_grouplist rb 256
```
