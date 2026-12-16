# bpf

Syscall **321** · kernel `sys_bpf` · source [`srcs/321.inc`](../../../srcs/321.inc)

```text
bpf cmd, attr, size, attr_common, size_common
```

Performs a BPF operation.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `cmd` | `rdi` | value | `int` |
| `attr` | `rsi` | pointer | `union bpf_attr *` |
| `size` | `rdx` | value | `unsigned int` |
| `attr_common` | `r10` | pointer | `struct bpf_common_attr *` |
| `size_common` | `r8` | value | `unsigned int` |

**Returns:** `rax` = result, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    bpf 0, p_attr, 64, p_attr_common, -1
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_attr rb 256
p_attr_common rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 0
    mov rbp, p_attr
    mov r12, 64
    mov r13, p_attr_common
    mov r14, -1
    bpf rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_attr rb 256
p_attr_common rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    bpf 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_attr rb 256
p_attr_common rb 256
```
