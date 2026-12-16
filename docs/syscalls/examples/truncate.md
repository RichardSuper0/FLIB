# truncate

Syscall **76** · kernel `sys_truncate` · source [`srcs/76.inc`](../../../srcs/76.inc)

```text
truncate path, length
```

Truncates a file by path.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `path` | `rdi` | pointer | path |
| `length` | `rsi` | value | new length |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    truncate p_path, 4096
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
    mov rbx, p_path
    mov rbp, 4096
    truncate rbx, rbp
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
    truncate 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
```
