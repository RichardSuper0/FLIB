# wait4

Syscall **61** · kernel `sys_wait4` · source [`srcs/61.inc`](../../../srcs/61.inc)

```text
wait4 pid, stat_addr, options, ru
```

Waits for a child process.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `pid` | `rdi` | value | `-1` = any child |
| `stat_addr` | `rsi` | pointer | status, `0` = ignore |
| `options` | `rdx` | value | `1` WNOHANG, `2` WUNTRACED |
| `ru` | `r10` | pointer | `struct rusage`, `0` = ignore |

**Returns:** `rax` = pid of the child, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    wait4 0, p_stat_addr, 4096, p_ru
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_stat_addr rb 256
p_ru rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 0
    mov rbp, p_stat_addr
    mov r12, 4096
    mov r13, p_ru
    wait4 rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_stat_addr rb 256
p_ru rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    wait4 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_stat_addr rb 256
p_ru rb 256
```
