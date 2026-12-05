# Syscalls

The syscall macros in **FLIB** are designed to be as lightweight and fast as possible. While I cannot guarantee 100% theoretical perfection in every edge case, they are heavily optimized at the instruction level, and I have put my best effort into them as an individual contributor.

## Design & Optimizations

* **Zero Overhead:** Macro-based expansion directly into raw `syscall` instructions without function call prologues or epilogues.
* **Byte-Level Encoding:** Automatically selects `xor reg32, reg32` for zeros, 3-byte `push/pop` (`pp`) for small immediates (`-128..127`), and 32-bit registers (`edi`, `esi`, `edx`) for static addresses/constants to avoid unnecessary `REX.W` prefixes.
* **Automatic Vectorization:** `read` (`0.inc`) and `print` (`1.inc`) automatically upgrade to `readv` (`19.inc`) and `printv` (`20.inc`) when multiple buffer/length pairs are passed.

---

## Available Syscalls (Linux x86-64)

| Number | File | Macro Signature | Description |
| :--- | :--- | :--- | :--- |
| `0` | `0.inc` | `read fd, buf, len [, buf2, len2, ...]` | Reads from a file descriptor (auto-switches to `readv` if multiple pairs are provided). |
| `1` | `1.inc` | `print fd, msg, len [, msg2, len2, ...]` | Writes to a file descriptor (auto-switches to `printv` if multiple pairs are provided). |
| `19` | `19.inc` | `readv fd, buf1, len1 [, buf2, len2, ...]` | Vectored read (`sys_readv`) using the stack for `iovec` structures. |
| `20` | `20.inc` | `printv fd, msg1, len1 [, msg2, len2, ...]` | Vectored write (`sys_writev`) using the stack for `iovec` structures. |
| `60` | `60.inc` | `exit [code]` | Terminates the process (defaults to exit code `0` if omitted). |

---

## Quick Example

```fasm
format ELF64 executable 3
entry _start

include 'std.inc' ;If you write in the root
;main with him or it is in the INCLUDE folder
;of fasm 1 

segment readable executable

_start:
    ; Single write (uses syscall 1)
    print 1, prompt, prompt_len

    ; Single read (uses syscall 0)
    read 0, input_buf, 32

    ; Multi-buffer write (auto-switches to syscall 20 / sys_writev)
    print 1, greeting, greeting_len, input_buf, rax

    ; Clean exit (defaults to 0)
    exit

segment readable writeable
prompt       db 'Name: '
prompt_len   = \$ - prompt
greeting     db 'Hello, '
greeting_len = \$ - greeting
input_buf    rb 32
```
