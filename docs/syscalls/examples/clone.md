# clone

Syscall **56** · kernel `sys_clone` · source [`srcs/56.inc`](../../../srcs/56.inc)

```text
clone flags, stack, ptid, ctid, tls
```

Creates a child process or thread.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `flags` | `rdi` | value | `CLONE_*` flags |
| `stack` | `rsi` | pointer | child stack top, `0` = share |
| `ptid` | `rdx` | pointer | parent tid pointer |
| `ctid` | `r10` | pointer | child tid pointer |
| `tls` | `r8` | value | TLS value |

**Returns:** `rax` = child tid in the parent, `0` in the child, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    clone 0, p_stack, p_ptid, p_ctid, -1
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_stack rb 256
p_ptid rb 256
p_ctid rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 0
    mov rbp, p_stack
    mov r12, p_ptid
    mov r13, p_ctid
    mov r14, -1
    clone rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_stack rb 256
p_ptid rb 256
p_ctid rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    clone 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_stack rb 256
p_ptid rb 256
p_ctid rb 256
```
