# listns

Syscall **470** · kernel `sys_listns` · source [`srcs/470.inc`](../../../srcs/470.inc)

```text
listns req, ns_ids, nr_ns_ids, flags
```

Lists namespaces.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `req` | `rdi` | pointer | `const struct ns_id_req *` |
| `ns_ids` | `rsi` | pointer | `u64 *` |
| `nr_ns_ids` | `rdx` | value | `size_t` |
| `flags` | `r10` | value | `unsigned int` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    listns p_req, p_ns_ids, 4096, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_req rb 256
p_ns_ids rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_req
    mov rbp, p_ns_ids
    mov r12, 4096
    mov r13, 0
    listns rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_req rb 256
p_ns_ids rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    listns 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_req rb 256
p_ns_ids rb 256
```
