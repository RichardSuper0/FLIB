# unlinkat

Syscall **263** · kernel `sys_unlinkat` · source [`srcs/263.inc`](../../../srcs/263.inc)

```text
unlinkat dfd, path, flag
```

Removes a name relative to a directory.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | directory descriptor |
| `path` | `rsi` | pointer | path |
| `flag` | `rdx` | value | `200h` = `AT_REMOVEDIR` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    unlinkat -100, p_path, 4096
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, -100
    mov rbp, p_path
    mov r12, 4096
    unlinkat rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    unlinkat 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
```
