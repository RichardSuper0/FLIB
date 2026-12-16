# getpriority

Syscall **140** · kernel `sys_getpriority` · source [`srcs/140.inc`](../../../srcs/140.inc)

```text
getpriority which, who
```

Gets a scheduling priority.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `which` | `rdi` | value | `int` |
| `who` | `rsi` | value | `int` |

**Returns:** `rax` = `20 - nice` (`1..40`), or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getpriority 1, 64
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
    getpriority rbx, rbp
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
    getpriority 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
