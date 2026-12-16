# capset

Syscall **126** · kernel `sys_capset` · source [`srcs/126.inc`](../../../srcs/126.inc)

```text
capset header, dat
```

Sets the capabilities of the calling process.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `header` | `rdi` | value | `cap_user_header_t` |
| `dat` | `rsi` | value | `const cap_user_data_t` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    capset 1, 64
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, 64
    capset rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    capset 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
