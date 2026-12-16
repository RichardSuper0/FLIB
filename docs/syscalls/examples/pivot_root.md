# pivot_root

Syscall **155** · kernel `sys_pivot_root` · source [`srcs/155.inc`](../../../srcs/155.inc)

```text
pivot_root new_root, put_old
```

Changes the root filesystem.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `new_root` | `rdi` | pointer | `const char *` |
| `put_old` | `rsi` | pointer | `const char *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    pivot_root p_new_root, p_put_old
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_new_root db '/tmp/flib_example', 0
p_put_old db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_new_root
    mov rbp, p_put_old
    pivot_root rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_new_root db '/tmp/flib_example', 0
p_put_old db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    pivot_root 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_new_root db '/tmp/flib_example', 0
p_put_old db '/tmp/flib_example', 0
```
