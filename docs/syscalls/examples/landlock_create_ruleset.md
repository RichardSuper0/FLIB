# landlock_create_ruleset

Syscall **444** · kernel `sys_landlock_create_ruleset` · source [`srcs/444.inc`](../../../srcs/444.inc)

```text
landlock_create_ruleset attr, size, flags
```

Creates a Landlock ruleset.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `attr` | `rdi` | pointer | `const struct landlock_ruleset_attr *` |
| `size` | `rsi` | value | `size_t` |
| `flags` | `rdx` | value | `__u32` |

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    landlock_create_ruleset p_attr, 64, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_attr rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_attr
    mov rbp, 64
    mov r12, 0
    landlock_create_ruleset rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_attr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    landlock_create_ruleset 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_attr rb 256
```
