# fsconfig

Syscall **431** · kernel `sys_fsconfig` · source [`srcs/431.inc`](../../../srcs/431.inc)

```text
fsconfig fs_fd, cmd, key, value, aux
```

Configures a filesystem context.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fs_fd` | `rdi` | value | `int` |
| `cmd` | `rsi` | value | `unsigned int` |
| `key` | `rdx` | pointer | `const char *` |
| `value` | `r10` | pointer | `const void *` |
| `aux` | `r8` | value | `int` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    fsconfig 1, 0, p_key, p_value, -1
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_key rb 256
p_value rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, 0
    mov r12, p_key
    mov r13, p_value
    mov r14, -1
    fsconfig rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_key rb 256
p_value rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    fsconfig 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_key rb 256
p_value rb 256
```
