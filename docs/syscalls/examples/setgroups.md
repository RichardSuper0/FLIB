# setgroups

Syscall **116** · kernel `sys_setgroups` · source [`srcs/116.inc`](../../../srcs/116.inc)

```text
setgroups gidsetsize, grouplist
```

Sets the supplementary group list.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `gidsetsize` | `rdi` | value | `int` |
| `grouplist` | `rsi` | pointer | `gid_t *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    setgroups 1, p_grouplist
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
    setgroups rbx, rbp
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
    setgroups 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_grouplist rb 256
```
