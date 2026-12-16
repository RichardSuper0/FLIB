# set_tid_address

Syscall **218** · kernel `sys_set_tid_address` · source [`srcs/218.inc`](../../../srcs/218.inc)

```text
set_tid_address tidptr
```

Sets the `clear_child_tid` address.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `tidptr` | `rdi` | pointer | address cleared on thread exit |

**Returns:** `rax` = thread id.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    set_tid_address p_tidptr
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tidptr rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_tidptr
    set_tid_address rbx
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tidptr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    set_tid_address 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tidptr rb 256
```
