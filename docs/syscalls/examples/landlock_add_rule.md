# landlock_add_rule

Syscall **445** · kernel `sys_landlock_add_rule` · source [`srcs/445.inc`](../../../srcs/445.inc)

```text
landlock_add_rule ruleset_fd, rule_type, rule_attr, flags
```

Adds a rule to a Landlock ruleset.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `ruleset_fd` | `rdi` | value | `int` |
| `rule_type` | `rsi` | value | `enum landlock_rule_type` |
| `rule_attr` | `rdx` | pointer | `const void *` |
| `flags` | `r10` | value | `__u32` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    landlock_add_rule 1, 64, p_rule_attr, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_rule_attr rb 256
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
    mov r12, p_rule_attr
    mov r13, 0
    landlock_add_rule rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_rule_attr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    landlock_add_rule 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_rule_attr rb 256
```
