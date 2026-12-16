# memfd_create

Syscall **319** · kernel `sys_memfd_create` · source [`srcs/319.inc`](../../../srcs/319.inc)

```text
memfd_create name, flags
```

Creates an anonymous file.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `name` | `rdi` | pointer | debug name |
| `flags` | `rsi` | value | `1` CLOEXEC |

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    memfd_create p_name, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_name db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_name
    mov rbp, 0
    memfd_create rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_name db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    memfd_create 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_name db '/tmp/flib_example', 0
```
