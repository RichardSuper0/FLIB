# clock_gettime

Syscall **228** · kernel `sys_clock_gettime` · source [`srcs/228.inc`](../../../srcs/228.inc)

```text
clock_gettime clk, tp
```

Gets a clock value.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `clk` | `rdi` | value | `0` REALTIME, `1` MONOTONIC |
| `tp` | `rsi` | pointer | `struct timespec` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    clock_gettime 1, p_tp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tp rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_tp
    clock_gettime rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tp rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    clock_gettime 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tp rb 256
```
