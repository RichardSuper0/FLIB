# listxattr

Syscall **194** · kernel `sys_listxattr` · source [`srcs/194.inc`](../../../srcs/194.inc)

```text
listxattr path, lst, size
```

Lists extended attributes by path.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `path` | `rdi` | pointer | `const char *` |
| `lst` | `rsi` | pointer | `char *` |
| `size` | `rdx` | value | `size_t` |

**Returns:** `rax` = number of items or bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    listxattr p_path, p_lst, 64
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
p_lst rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_path
    mov rbp, p_lst
    mov r12, 64
    listxattr rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
p_lst rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    listxattr 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
p_lst rb 256
```
