# Syscalls

The syscall macros in **FLIB** are designed to be as lightweight and fast as possible. Every macro expands inline into the shortest instruction sequence that loads the arguments and executes `syscall`. There are no helper functions, no call frames and no stack cleanup.

## Design & Optimizations

* **Zero Overhead:** Macro-based expansion directly into raw `syscall` instructions, without function call prologues or epilogues.
* **Byte-Level Encoding:** Each argument is encoded with the smallest form that is correct for its value (see [Argument encoding](#argument-encoding)).
* **Zero-Register Tracking:** `xors` skips a redundant `xor reg32, reg32` when the register is already known to be zero.
* **Syscall Number Last:** `rax` is loaded right before `syscall`, so `rax` can safely be passed as an argument.
* **Automatic Vectorization:** `read` (`0.inc`) and `print` (`1.inc`) upgrade to `readv` (`19.inc`) and `printv` (`20.inc`) when more than one buffer/length pair is passed.

---

## Using FLIB

```fasm
include 'std.inc'
```

`std.inc` only includes `srcs/loader.inc`, which includes `utils.inc` first and then every `<syscall number>.inc` in numerical order. Put the repository folder next to your source, or add it to the `INCLUDE` environment variable of `fasm`:

```sh
INCLUDE=/path/to/FLIB fasm program.asm program
```

---

## Calling convention

Arguments follow the Linux x86-64 syscall ABI, in this order:

| Argument | 1 | 2 | 3 | 4 | 5 | 6 |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| 64-bit register | `rdi` | `rsi` | `rdx` | `r10` | `r8` | `r9` |
| 32-bit register | `edi` | `esi` | `edx` | `r10d` | `r8d` | `r9d` |

* The 4th argument is always `r10`, never `rcx`.
* The syscall number is placed in `rax`, and the result comes back in `rax`.
* A result between `-4095` and `-1` is `-errno`.
* The kernel destroys only `rax`, `rcx` and `r11`. All other registers are preserved.
* Omitted arguments and the literal `0` are loaded as zero.

---

## Argument encoding

Two kinds of arguments exist. A **value** (`fd`, `length`, `flags`, ...) accepts an immediate, a constant, a label or a register. A **pointer** (`buf`, `path`, ...) accepts a label, an address constant or a register.

| Argument passed | Emitted code | Size |
| :--- | :--- | :--- |
| the register it already has to be in (e.g. `rdi` for the 1st) | nothing | 0 bytes |
| `0` or omitted | `xor reg32, reg32` (skipped if already zero) | 2 bytes (3 with `r8`-`r15`) |
| 64-bit register (`rbx`, `rax`, ...) | `mov reg64, src` | 3 bytes |
| value `-128..127` | `push imm8` / `pop reg64` (`pp`) | 3 bytes |
| value `128..0FFFFFFFFh`, label, address | `mov reg32, imm32` | 5 bytes |
| value `< -128` or `> 0FFFFFFFFh` | `mov reg64, imm` | 7 or 10 bytes |
| 32-bit register (`eax`, `ebx`, ...) | `mov reg32, src` (zero-extends) | 2 bytes |

The syscall number is loaded with `pp n, rax` (3 bytes) when `n` is `0..127`, otherwise with `mov eax, n` (5 bytes). Syscall `0` uses `xors eax`.

32-bit loads zero-extend, so labels (which live below 4 GiB in a static `format ELF64 executable`) cost no `REX.W` prefix.

---

## Utilities (`utils.inc`)

| Name | Description |
| :--- | :--- |
| `rregs` | List of all 64-bit registers. Used as `if arg in <rregs>`. |
| `pp val, reg` | `push val` / `pop reg`. Three bytes for a signed 8-bit immediate. |
| `xors reg32` | `xor reg32, reg32` only if `reg32` is not already known to be zero. |
| `zreset` | Forgets every known zero register. |
| `syscall` | Executes `syscall` and marks `eax`, `ecx` and `r11d` as unknown. |

`xors` keeps one flag per 32-bit register. These instructions update the flags automatically, so the tracker is never stale:

* **Register written:** `mov`, `movzx`, `movsx`, `movsxd`, `lea`, `add`, `sub`, `adc`, `sbb`, `xor`, `or`, `and`, `inc`, `dec`, `neg`, `not`, `shl`, `shr`, `sal`, `sar`, `rol`, `ror`, `rcl`, `rcr`, `shld`, `shrd`, `bswap`, `pop`, `bsf`, `bsr`, `popcnt`, `lzcnt`, `tzcnt`, `bts`, `btr`, `btc`, the `cmovcc` and `setcc` forms for `e ne z nz a ae b be g ge l le s ns c nc` mark their destination register as unknown.
* **Everything forgotten (`zreset`):** `mul`, `imul`, `div`, `idiv`, `xchg`, `xadd`, `cmpxchg`, `lock`, `cpuid`, `rdtsc`, `rdtscp`, `cqo`, `cdq`, `cdqe`, `cwde`, the string instructions (`rep`, `movs*`, `stos*`, `lods*`, `scas*`, `cmps*`), `call`, `ret`, `jmp` and every conditional jump, `loop*`, `jrcxz` and `jecxz`.

**The tracker follows the source text, not the control flow.** It cannot see labels. Call `zreset` right after any label that can be reached from somewhere else (the top of a loop, a jump target). Without it, an `xors` right after the label can be skipped even though another path changed the register.

---

## Rules and limitations

* **Argument registers are loaded in order.** If an argument lives in a register that an earlier argument already overwrote, the value is lost. For example `open rsi, rdi` loads `rdi` from `rsi` first, which destroys the `rdi` value that the second argument still needs. Keep values in `rbx`, `rbp`, `r12`-`r15` or `rax`.
* **`rax` is safe to pass** as any argument, because it is loaded last.
* **No stack cleanup.** `readv` and `printv` (and `read` and `print` with several pairs) leave their `iovec` array on the stack. Save and restore `rsp` yourself when you call them in a loop:

```fasm
mov rbp, rsp
print 1, a, a_len, b, b_len
mov rsp, rbp
```

* **Stack addresses need `lea`.** Pointer arguments take labels or registers. To pass a stack buffer, load it first: `lea rsi, [rsp+8]`, then `read 0, rsi, 64`.
* **Labels are 32-bit.** Pointer labels are loaded with `mov reg32, label`. This is correct in a static executable below 4 GiB.
* **Macros hide instructions.** The names in `utils.inc` and every syscall name are macros. Do not use them as label or variable names. Avoid FASM keywords as labels too (`st`, `ss`, `data`, `lock`, `file`, ...).
* **`pause` (syscall 34)** is not provided, because `pause` is also an x86 instruction.
* **Exit codes** are the low 8 bits.

---

## Syscall index (Linux x86-64)

| Number | Macro | Signature | Description |
| :--- | :--- | :--- | :--- |
| `0` | [`read`](#read) | `read fd, buf, len [, buf2, len2, ...]` | Reads from a file descriptor. With extra `buf, len` pairs it switches to `readv` automatically. |
| `1` | [`print`](#print) | `print fd, msg, len [, msg2, len2, ...]` | Writes to a file descriptor (`write`). With extra `msg, len` pairs it switches to `printv` automatically. |
| `2` | [`open`](#open) | `open file, flags, mode` | Opens a file. |
| `3` | [`close`](#close) | `close fd` | Closes a file descriptor. |
| `4` | [`stat`](#stat) | `stat file, buf` | Gets file status by path. |
| `5` | [`fstat`](#fstat) | `fstat fd, buf` | Gets file status by descriptor. |
| `6` | [`lstat`](#lstat) | `lstat file, buf` | Gets file status without following a final symlink. |
| `7` | [`poll`](#poll) | `poll fds, nfds, timeout` | Waits for events on file descriptors. |
| `8` | [`lseek`](#lseek) | `lseek fd, offset, whence` | Repositions the file offset. |
| `9` | [`mmap`](#mmap) | `mmap addr, length, prot, flags, fd, offset` | Maps memory. |
| `10` | [`mprotect`](#mprotect) | `mprotect addr, length, prot` | Changes memory protection. |
| `11` | [`munmap`](#munmap) | `munmap addr, length` | Unmaps memory. |
| `12` | [`brk`](#brk) | `brk addr` | Sets or queries the program break. |
| `13` | [`rt_sigaction`](#rt_sigaction) | `rt_sigaction sig, act, oact, sigsetsize` | Installs a signal handler. |
| `14` | [`rt_sigprocmask`](#rt_sigprocmask) | `rt_sigprocmask how, set, oset, sigsetsize` | Examines or changes the blocked signals. |
| `15` | [`rt_sigreturn`](#rt_sigreturn) | `rt_sigreturn` | Returns from a signal handler (used by `sa_restorer`). |
| `16` | [`ioctl`](#ioctl) | `ioctl fd, cmd, arg` | Device control. |
| `17` | [`pread64`](#pread64) | `pread64 fd, buf, count, offset` | Reads at an offset without moving the file position. |
| `18` | [`pwrite64`](#pwrite64) | `pwrite64 fd, buf, count, offset` | Writes at an offset without moving the file position. |
| `19` | [`readv`](#readv) | `readv fd, buf1, len1 [, buf2, len2, ...]` | Vectored read. Builds the `iovec` array on the stack, with one `buf, len` pair per element, in the given order. |
| `20` | [`printv`](#printv) | `printv fd, msg1, len1 [, msg2, len2, ...]` | Vectored write (`writev`). Builds the `iovec` array on the stack, with one `msg, len` pair per element, in the given order. |
| `21` | [`access`](#access) | `access file, mode` | Checks file permissions. |
| `22` | [`pipe`](#pipe) | `pipe fds` | Creates a pipe. |
| `23` | [`select`](#select) | `select nfds, readfds, writefds, exceptfds, timeout` | Synchronous I/O multiplexing. |
| `24` | [`sched_yield`](#sched_yield) | `sched_yield` | Yields the processor. |
| `25` | [`mremap`](#mremap) | `mremap addr, old_len, new_len, flags, new_addr` | Resizes or moves a mapping. |
| `26` | [`msync`](#msync) | `msync addr, length, flags` | Synchronizes a mapping with its file. |
| `27` | [`mincore`](#mincore) | `mincore addr, length, vec` | Reports which pages are resident. |
| `28` | [`madvise`](#madvise) | `madvise addr, length, advice` | Gives advice about memory use. |
| `29` | [`shmget`](#shmget) | `shmget key, size, shmflg` | Gets a System V shared memory segment. |
| `30` | [`shmat`](#shmat) | `shmat shmid, shmaddr, shmflg` | Attaches a shared memory segment. |
| `31` | [`shmctl`](#shmctl) | `shmctl shmid, cmd, buf` | Controls a shared memory segment. |
| `32` | [`dup`](#dup) | `dup fd` | Duplicates a descriptor. |
| `33` | [`dup2`](#dup2) | `dup2 oldfd, newfd` | Duplicates a descriptor onto a given number. |
| `35` | [`nanosleep`](#nanosleep) | `nanosleep req, rem` | Sleeps with nanosecond resolution. |
| `36` | [`getitimer`](#getitimer) | `getitimer which, value` | Reads an interval timer. |
| `37` | [`alarm`](#alarm) | `alarm seconds` | Schedules `SIGALRM`. |
| `38` | [`setitimer`](#setitimer) | `setitimer which, value, ovalue` | Sets an interval timer. |
| `39` | [`getpid`](#getpid) | `getpid` | Gets the process id. |
| `40` | [`sendfile`](#sendfile) | `sendfile out_fd, in_fd, offset, count` | Copies data between descriptors inside the kernel. |
| `41` | [`socket`](#socket) | `socket family, type, protocol` | Creates a socket. |
| `42` | [`connect`](#connect) | `connect fd, addr, addrlen` | Connects a socket. |
| `43` | [`accept`](#accept) | `accept fd, addr, addrlen` | Accepts a connection. |
| `44` | [`sendto`](#sendto) | `sendto fd, buf, len, flags, addr, addrlen` | Sends a message on a socket. |
| `45` | [`recvfrom`](#recvfrom) | `recvfrom fd, buf, len, flags, addr, addrlen` | Receives a message from a socket. |
| `46` | [`sendmsg`](#sendmsg) | `sendmsg fd, msg, flags` | Sends a message using `msghdr`. |
| `47` | [`recvmsg`](#recvmsg) | `recvmsg fd, msg, flags` | Receives a message using `msghdr`. |
| `48` | [`shutdown`](#shutdown) | `shutdown fd, how` | Shuts down part of a connection. |
| `49` | [`bind`](#bind) | `bind fd, addr, addrlen` | Binds a socket to an address. |
| `50` | [`listen`](#listen) | `listen fd, backlog` | Marks a socket as passive. |
| `51` | [`getsockname`](#getsockname) | `getsockname fd, addr, addrlen` | Gets the local address. |
| `52` | [`getpeername`](#getpeername) | `getpeername fd, addr, addrlen` | Gets the peer address. |
| `53` | [`socketpair`](#socketpair) | `socketpair family, type, protocol, sv` | Creates a pair of connected sockets. |
| `54` | [`setsockopt`](#setsockopt) | `setsockopt fd, level, optname, optval, optlen` | Sets a socket option. |
| `55` | [`getsockopt`](#getsockopt) | `getsockopt fd, level, optname, optval, optlen` | Gets a socket option. |
| `56` | [`clone`](#clone) | `clone flags, stack, ptid, ctid, tls` | Creates a child process or thread. |
| `57` | [`fork`](#fork) | `fork` | Creates a child process. |
| `58` | [`vfork`](#vfork) | `vfork` | Creates a child that shares memory until it execs or exits. |
| `59` | [`execve`](#execve) | `execve file, argv, envp` | Executes a program. |
| `60` | [`exit`](#exit) | `exit code` | Terminates the calling thread. |
| `61` | [`wait4`](#wait4) | `wait4 pid, stat_addr, options, ru` | Waits for a child process. |
| `62` | [`kill`](#kill) | `kill pid, sig` | Sends a signal. |
| `63` | [`uname`](#uname) | `uname buf` | Gets system information. |
| `72` | [`fcntl`](#fcntl) | `fcntl fd, cmd, arg` | Manipulates a descriptor. |
| `73` | [`flock`](#flock) | `flock fd, cmd` | Applies an advisory lock. |
| `74` | [`fsync`](#fsync) | `fsync fd` | Flushes a file to storage. |
| `75` | [`fdatasync`](#fdatasync) | `fdatasync fd` | Flushes file data to storage. |
| `76` | [`truncate`](#truncate) | `truncate path, length` | Truncates a file by path. |
| `77` | [`ftruncate`](#ftruncate) | `ftruncate fd, length` | Truncates a file by descriptor. |
| `78` | [`getdents`](#getdents) | `getdents fd, dirent, count` | Reads directory entries (legacy format). |
| `79` | [`getcwd`](#getcwd) | `getcwd buf, size` | Gets the current directory. |
| `80` | [`chdir`](#chdir) | `chdir path` | Changes the current directory. |
| `81` | [`fchdir`](#fchdir) | `fchdir fd` | Changes the current directory by descriptor. |
| `82` | [`rename`](#rename) | `rename old, new` | Renames a file. |
| `83` | [`mkdir`](#mkdir) | `mkdir path, mode` | Creates a directory. |
| `84` | [`rmdir`](#rmdir) | `rmdir path` | Removes an empty directory. |
| `85` | [`creat`](#creat) | `creat path, mode` | Creates or truncates a file. |
| `86` | [`link`](#link) | `link old, new` | Creates a hard link. |
| `87` | [`unlink`](#unlink) | `unlink path` | Removes a name. |
| `88` | [`symlink`](#symlink) | `symlink target, linkpath` | Creates a symbolic link. |
| `89` | [`readlink`](#readlink) | `readlink path, buf, bufsiz` | Reads a symbolic link. |
| `90` | [`chmod`](#chmod) | `chmod file, mode` | Changes permissions by path. |
| `91` | [`fchmod`](#fchmod) | `fchmod fd, mode` | Changes permissions by descriptor. |
| `92` | [`chown`](#chown) | `chown file, user, group` | Changes ownership by path. |
| `93` | [`fchown`](#fchown) | `fchown fd, user, group` | Changes ownership by descriptor. |
| `94` | [`lchown`](#lchown) | `lchown file, user, group` | Changes ownership without following a final symlink. |
| `95` | [`umask`](#umask) | `umask mask` | Sets the file creation mask. |
| `96` | [`gettimeofday`](#gettimeofday) | `gettimeofday tv, tz` | Gets the time of day. |
| `97` | [`getrlimit`](#getrlimit) | `getrlimit resource, rlim` | Gets a resource limit. |
| `98` | [`getrusage`](#getrusage) | `getrusage who, ru` | Gets resource usage. |
| `99` | [`sysinfo`](#sysinfo) | `sysinfo info` | Gets system statistics. |
| `100` | [`times`](#times) | `times tbuf` | Gets process times. |
| `101` | [`ptrace`](#ptrace) | `ptrace request, pid, addr, data` | Traces a process. |
| `102` | [`getuid`](#getuid) | `getuid` | Gets the real user id. |
| `103` | [`syslog`](#syslog) | `syslog type, buf, len` | Reads the kernel log. |
| `104` | [`getgid`](#getgid) | `getgid` | Gets the real group id. |
| `105` | [`setuid`](#setuid) | `setuid uid` | Sets the user id. |
| `106` | [`setgid`](#setgid) | `setgid gid` | Sets the group id. |
| `107` | [`geteuid`](#geteuid) | `geteuid` | Gets the effective user id. |
| `108` | [`getegid`](#getegid) | `getegid` | Gets the effective group id. |
| `109` | [`setpgid`](#setpgid) | `setpgid pid, pgid` | Sets the process group. |
| `110` | [`getppid`](#getppid) | `getppid` | Gets the parent process id. |
| `111` | [`getpgrp`](#getpgrp) | `getpgrp` | Gets the process group id. |
| `112` | [`setsid`](#setsid) | `setsid` | Creates a new session. |
| `113` | [`setreuid`](#setreuid) | `setreuid ruid, euid` | Sets real and effective user ids. |
| `114` | [`setregid`](#setregid) | `setregid rgid, egid` | Sets real and effective group ids. |
| `121` | [`getpgid`](#getpgid) | `getpgid pid` | Gets a process group id. |
| `124` | [`getsid`](#getsid) | `getsid pid` | Gets a session id. |
| `131` | [`sigaltstack`](#sigaltstack) | `sigaltstack uss, uoss` | Sets or gets the alternate signal stack. |
| `157` | [`prctl`](#prctl) | `prctl option, arg2, arg3, arg4, arg5` | Process control. |
| `158` | [`arch_prctl`](#arch_prctl) | `arch_prctl code, addr` | Sets architecture-specific thread state. |
| `160` | [`setrlimit`](#setrlimit) | `setrlimit resource, rlim` | Sets a resource limit. |
| `161` | [`chroot`](#chroot) | `chroot path` | Changes the root directory. |
| `162` | [`sync`](#sync) | `sync` | Flushes all filesystems. |
| `165` | [`mount`](#mount) | `mount dev_name, dir_name, type, flags, data` | Mounts a filesystem. |
| `166` | [`umount2`](#umount2) | `umount2 target, flags` | Unmounts a filesystem. |
| `186` | [`gettid`](#gettid) | `gettid` | Gets the thread id. |
| `200` | [`tkill`](#tkill) | `tkill tid, sig` | Sends a signal to a thread. |
| `201` | [`time`](#time) | `time tloc` | Gets the time in seconds. |
| `202` | [`futex`](#futex) | `futex uaddr, op, val, utime, uaddr2, val3` | Fast user-space locking. |
| `213` | [`epoll_create`](#epoll_create) | `epoll_create size` | Creates an epoll instance. |
| `217` | [`getdents64`](#getdents64) | `getdents64 fd, dirent, count` | Reads directory entries. |
| `218` | [`set_tid_address`](#set_tid_address) | `set_tid_address tidptr` | Sets the `clear_child_tid` address. |
| `228` | [`clock_gettime`](#clock_gettime) | `clock_gettime clk, tp` | Gets a clock value. |
| `229` | [`clock_getres`](#clock_getres) | `clock_getres clk, tp` | Gets a clock resolution. |
| `230` | [`clock_nanosleep`](#clock_nanosleep) | `clock_nanosleep clk, flags, rqtp, rmtp` | Sleeps on a given clock. |
| `231` | [`exit_group`](#exit_group) | `exit_group code` | Terminates every thread of the process. |
| `232` | [`epoll_wait`](#epoll_wait) | `epoll_wait epfd, events, maxevents, timeout` | Waits for epoll events. |
| `233` | [`epoll_ctl`](#epoll_ctl) | `epoll_ctl epfd, op, fd, event` | Controls an epoll instance. |
| `234` | [`tgkill`](#tgkill) | `tgkill tgid, tid, sig` | Sends a signal to a thread of a group. |
| `257` | [`openat`](#openat) | `openat dfd, file, flags, mode` | Opens a file relative to a directory. |
| `258` | [`mkdirat`](#mkdirat) | `mkdirat dfd, path, mode` | Creates a directory relative to a directory. |
| `262` | [`newfstatat`](#newfstatat) | `newfstatat dfd, file, buf, flag` | Gets file status relative to a directory. |
| `263` | [`unlinkat`](#unlinkat) | `unlinkat dfd, path, flag` | Removes a name relative to a directory. |
| `264` | [`renameat`](#renameat) | `renameat olddfd, oldname, newdfd, newname` | Renames relative to directories. |
| `267` | [`readlinkat`](#readlinkat) | `readlinkat dfd, path, buf, bufsiz` | Reads a symbolic link relative to a directory. |
| `268` | [`fchmodat`](#fchmodat) | `fchmodat dfd, file, mode` | Changes permissions relative to a directory. |
| `269` | [`faccessat`](#faccessat) | `faccessat dfd, file, mode` | Checks permissions relative to a directory. |
| `270` | [`pselect6`](#pselect6) | `pselect6 n, inp, outp, exp, tsp, sig` | `select` with a timespec and signal mask. |
| `271` | [`ppoll`](#ppoll) | `ppoll ufds, nfds, tsp, sigmask, sigsetsize` | `poll` with a timespec and signal mask. |
| `281` | [`epoll_pwait`](#epoll_pwait) | `epoll_pwait epfd, events, maxevents, timeout, sigmask, sigsetsize` | `epoll_wait` with a signal mask. |
| `284` | [`eventfd`](#eventfd) | `eventfd count` | Creates an event descriptor. |
| `285` | [`fallocate`](#fallocate) | `fallocate fd, mode, offset, len` | Preallocates file space. |
| `288` | [`accept4`](#accept4) | `accept4 fd, addr, addrlen, flags` | Accepts a connection with flags. |
| `290` | [`eventfd2`](#eventfd2) | `eventfd2 count, flags` | Creates an event descriptor with flags. |
| `291` | [`epoll_create1`](#epoll_create1) | `epoll_create1 flags` | Creates an epoll instance. |
| `292` | [`dup3`](#dup3) | `dup3 oldfd, newfd, flags` | Duplicates a descriptor with flags. |
| `293` | [`pipe2`](#pipe2) | `pipe2 fds, flags` | Creates a pipe with flags. |
| `302` | [`prlimit64`](#prlimit64) | `prlimit64 pid, resource, new_rlim, old_rlim` | Gets or sets a resource limit of a process. |
| `316` | [`renameat2`](#renameat2) | `renameat2 olddfd, oldname, newdfd, newname, flags` | Renames with flags. |
| `318` | [`getrandom`](#getrandom) | `getrandom buf, count, flags` | Gets random bytes. |
| `319` | [`memfd_create`](#memfd_create) | `memfd_create name, flags` | Creates an anonymous file. |
| `322` | [`execveat`](#execveat) | `execveat dfd, file, argv, envp, flags` | Executes a program relative to a directory. |
| `332` | [`statx`](#statx) | `statx dfd, file, flags, mask, buffer` | Gets extended file status. |
| `425` | [`io_uring_setup`](#io_uring_setup) | `io_uring_setup entries, params` | Creates an io_uring instance. |
| `426` | [`io_uring_enter`](#io_uring_enter) | `io_uring_enter fd, to_submit, min_complete, flags, sig, sigsz` | Submits and waits for io_uring work. |
| `427` | [`io_uring_register`](#io_uring_register) | `io_uring_register fd, opcode, arg, nr_args` | Registers resources with io_uring. |
| `435` | [`clone3`](#clone3) | `clone3 uargs, size` | Creates a child with extended arguments. |
| `439` | [`faccessat2`](#faccessat2) | `faccessat2 dfd, file, mode, flags` | Checks permissions with flags. |

---

## Reference

Every example assumes the labels it uses exist in your data section, and that a register such as `rbx` holds the value named in the example. The complete programs at the end of this page assemble as they are.

### read

`read fd, buf, len [, buf2, len2, ...]` · syscall `0` · [`srcs/0.inc`](../srcs/0.inc)

Reads from a file descriptor. With extra `buf, len` pairs it switches to `readv` automatically.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |
| `buf` | `rsi` | pointer | destination buffer |
| `len` | `rdx` | value | bytes to read |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
read 0, buf, 64
read rbx, buf, 64, buf2, 64
```

### print

`print fd, msg, len [, msg2, len2, ...]` · syscall `1` · [`srcs/1.inc`](../srcs/1.inc)

Writes to a file descriptor (`write`). With extra `msg, len` pairs it switches to `printv` automatically.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |
| `msg` | `rsi` | pointer | source buffer |
| `len` | `rdx` | value | bytes to write |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
print 1, msg, msg_len
print 1, msg, msg_len, msg, msg_len
```

### open

`open file, flags, mode` · syscall `2` · [`srcs/2.inc`](../srcs/2.inc)

Opens a file.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `file` | `rdi` | pointer | path of the file (NUL-terminated) |
| `flags` | `rsi` | value | `O_*` flags, `0` or omitted = `O_RDONLY` |
| `mode` | `rdx` | value | permission bits used with `O_CREAT`, `0` or omitted = none |

**Returns:** `rax` = new file descriptor, or `-errno`.

```fasm
open path, 0102o, 644o
```

### close

`close fd` · syscall `3` · [`srcs/3.inc`](../srcs/3.inc)

Closes a file descriptor.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
close rbx
```

### stat

`stat file, buf` · syscall `4` · [`srcs/4.inc`](../srcs/4.inc)

Gets file status by path.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `file` | `rdi` | pointer | path |
| `buf` | `rsi` | pointer | `struct stat` buffer (144 bytes) |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
stat path, sbuf
```

### fstat

`fstat fd, buf` · syscall `5` · [`srcs/5.inc`](../srcs/5.inc)

Gets file status by descriptor.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |
| `buf` | `rsi` | pointer | `struct stat` buffer (144 bytes) |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
fstat rbx, sbuf
```

### lstat

`lstat file, buf` · syscall `6` · [`srcs/6.inc`](../srcs/6.inc)

Gets file status without following a final symlink.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `file` | `rdi` | pointer | path |
| `buf` | `rsi` | pointer | `struct stat` buffer (144 bytes) |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
lstat path, sbuf
```

### poll

`poll fds, nfds, timeout` · syscall `7` · [`srcs/7.inc`](../srcs/7.inc)

Waits for events on file descriptors.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fds` | `rdi` | pointer | array of `struct pollfd` |
| `nfds` | `rsi` | value | number of entries |
| `timeout` | `rdx` | value | milliseconds, `-1` = infinite |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
poll pfds, 1, -1
```

### lseek

`lseek fd, offset, whence` · syscall `8` · [`srcs/8.inc`](../srcs/8.inc)

Repositions the file offset.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |
| `offset` | `rsi` | value | offset |
| `whence` | `rdx` | value | `0` SET, `1` CUR, `2` END |

**Returns:** `rax` = new offset, or `-errno`.

```fasm
lseek rbx, 0, 2
```

### mmap

`mmap addr, length, prot, flags, fd, offset` · syscall `9` · [`srcs/9.inc`](../srcs/9.inc)

Maps memory.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `addr` | `rdi` | pointer | hint address, `0` = kernel chooses |
| `length` | `rsi` | value | length in bytes |
| `prot` | `rdx` | value | `PROT_*` (`1` R, `2` W, `4` X) |
| `flags` | `r10` | value | `MAP_*` (`1` SHARED, `2` PRIVATE, `20h` ANONYMOUS) |
| `fd` | `r8` | value | file descriptor, `-1` for anonymous |
| `offset` | `r9` | value | file offset |

**Returns:** `rax` = mapped address, or `-errno` (value above `-4096`).

```fasm
mmap 0, 4096, 3, 22h, -1, 0
```

### mprotect

`mprotect addr, length, prot` · syscall `10` · [`srcs/10.inc`](../srcs/10.inc)

Changes memory protection.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `addr` | `rdi` | pointer | page-aligned address |
| `length` | `rsi` | value | length |
| `prot` | `rdx` | value | `PROT_*` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
mprotect rax, 4096, 5
```

### munmap

`munmap addr, length` · syscall `11` · [`srcs/11.inc`](../srcs/11.inc)

Unmaps memory.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `addr` | `rdi` | pointer | page-aligned address |
| `length` | `rsi` | value | length |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
munmap rax, 4096
```

### brk

`brk addr` · syscall `12` · [`srcs/12.inc`](../srcs/12.inc)

Sets or queries the program break.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `addr` | `rdi` | pointer | new program break, `0` = query |

**Returns:** `rax` = current break.

```fasm
brk 0
```

### rt_sigaction

`rt_sigaction sig, act, oact, sigsetsize` · syscall `13` · [`srcs/13.inc`](../srcs/13.inc)

Installs a signal handler.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `sig` | `rdi` | value | signal number |
| `act` | `rsi` | pointer | new `struct sigaction` |
| `oact` | `rdx` | pointer | old `struct sigaction`, `0` = none |
| `sigsetsize` | `r10` | value | always `8` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
rt_sigaction 2, act, 0, 8
```

### rt_sigprocmask

`rt_sigprocmask how, set, oset, sigsetsize` · syscall `14` · [`srcs/14.inc`](../srcs/14.inc)

Examines or changes the blocked signals.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `how` | `rdi` | value | `0` BLOCK, `1` UNBLOCK, `2` SETMASK |
| `set` | `rsi` | pointer | new mask |
| `oset` | `rdx` | pointer | old mask, `0` = none |
| `sigsetsize` | `r10` | value | always `8` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
rt_sigprocmask 0, sigset, 0, 8
```

### rt_sigreturn

`rt_sigreturn` · syscall `15` · [`srcs/15.inc`](../srcs/15.inc)

Returns from a signal handler (used by `sa_restorer`).

**Returns:** does not return.

```fasm
rt_sigreturn
```

### ioctl

`ioctl fd, cmd, arg` · syscall `16` · [`srcs/16.inc`](../srcs/16.inc)

Device control.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |
| `cmd` | `rsi` | value | request code |
| `arg` | `rdx` | value | pointer or value |

**Returns:** `rax` = result, or `-errno`.

```fasm
ioctl 1, 5401h, termios
```

### pread64

`pread64 fd, buf, count, offset` · syscall `17` · [`srcs/17.inc`](../srcs/17.inc)

Reads at an offset without moving the file position.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |
| `buf` | `rsi` | pointer | destination |
| `count` | `rdx` | value | bytes to read |
| `offset` | `r10` | value | file offset |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
pread64 rbx, buf, 64, 0
```

### pwrite64

`pwrite64 fd, buf, count, offset` · syscall `18` · [`srcs/18.inc`](../srcs/18.inc)

Writes at an offset without moving the file position.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |
| `buf` | `rsi` | pointer | source |
| `count` | `rdx` | value | bytes to write |
| `offset` | `r10` | value | file offset |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
pwrite64 rbx, msg, msg_len, 0
```

### readv

`readv fd, buf1, len1 [, buf2, len2, ...]` · syscall `19` · [`srcs/19.inc`](../srcs/19.inc)

Vectored read. Builds the `iovec` array on the stack, with one `buf, len` pair per element, in the given order.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |
| `buf1, buf2, ...` | `stack (`iovec`)` | pointer | destination buffers |
| `len1, len2, ...` | `stack (`iovec`)` | value | lengths |

**Returns:** `rax` = number of bytes, or `-errno`.

**Note:** The `iovec` array stays on the stack (`16 * pairs` bytes). `rsp` is not restored.

```fasm
readv rbx, buf, 8, buf2, 8
```

### printv

`printv fd, msg1, len1 [, msg2, len2, ...]` · syscall `20` · [`srcs/20.inc`](../srcs/20.inc)

Vectored write (`writev`). Builds the `iovec` array on the stack, with one `msg, len` pair per element, in the given order.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |
| `msg1, msg2, ...` | `stack (`iovec`)` | pointer | source buffers |
| `len1, len2, ...` | `stack (`iovec`)` | value | lengths |

**Returns:** `rax` = number of bytes, or `-errno`.

**Note:** The `iovec` array stays on the stack (`16 * pairs` bytes). `rsp` is not restored.

```fasm
printv 1, msg, 5, nl, 1
```

### access

`access file, mode` · syscall `21` · [`srcs/21.inc`](../srcs/21.inc)

Checks file permissions.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `file` | `rdi` | pointer | path |
| `mode` | `rsi` | value | `0` F_OK, `1` X_OK, `2` W_OK, `4` R_OK |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
access path, 4
```

### pipe

`pipe fds` · syscall `22` · [`srcs/22.inc`](../srcs/22.inc)

Creates a pipe.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fds` | `rdi` | pointer | two 32-bit descriptors: read end, write end |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
pipe fds
```

### select

`select nfds, readfds, writefds, exceptfds, timeout` · syscall `23` · [`srcs/23.inc`](../srcs/23.inc)

Synchronous I/O multiplexing.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `nfds` | `rdi` | value | highest descriptor + 1 |
| `readfds` | `rsi` | pointer | read set |
| `writefds` | `rdx` | pointer | write set |
| `exceptfds` | `r10` | pointer | except set |
| `timeout` | `r8` | pointer | `struct timeval`, `0` = infinite |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
select 4, rset, 0, 0, 0
```

### sched_yield

`sched_yield` · syscall `24` · [`srcs/24.inc`](../srcs/24.inc)

Yields the processor.

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
sched_yield
```

### mremap

`mremap addr, old_len, new_len, flags, new_addr` · syscall `25` · [`srcs/25.inc`](../srcs/25.inc)

Resizes or moves a mapping.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `addr` | `rdi` | pointer | old address |
| `old_len` | `rsi` | value | old length |
| `new_len` | `rdx` | value | new length |
| `flags` | `r10` | value | `1` MAYMOVE, `2` FIXED |
| `new_addr` | `r8` | pointer | target address with `MREMAP_FIXED` |

**Returns:** `rax` = new address, or `-errno`.

```fasm
mremap rax, 4096, 8192, 1, 0
```

### msync

`msync addr, length, flags` · syscall `26` · [`srcs/26.inc`](../srcs/26.inc)

Synchronizes a mapping with its file.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `addr` | `rdi` | pointer | address |
| `length` | `rsi` | value | length |
| `flags` | `rdx` | value | `1` ASYNC, `2` INVALIDATE, `4` SYNC |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
msync rax, 4096, 4
```

### mincore

`mincore addr, length, vec` · syscall `27` · [`srcs/27.inc`](../srcs/27.inc)

Reports which pages are resident.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `addr` | `rdi` | pointer | page-aligned address |
| `length` | `rsi` | value | length |
| `vec` | `rdx` | pointer | one byte per page |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
mincore rax, 4096, buf
```

### madvise

`madvise addr, length, advice` · syscall `28` · [`srcs/28.inc`](../srcs/28.inc)

Gives advice about memory use.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `addr` | `rdi` | pointer | page-aligned address |
| `length` | `rsi` | value | length |
| `advice` | `rdx` | value | `MADV_*` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
madvise rax, 4096, 4
```

### shmget

`shmget key, size, shmflg` · syscall `29` · [`srcs/29.inc`](../srcs/29.inc)

Gets a System V shared memory segment.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `key` | `rdi` | value | key, `0` = `IPC_PRIVATE` |
| `size` | `rsi` | value | segment size |
| `shmflg` | `rdx` | value | flags and permissions |

**Returns:** `rax` = result, or `-errno`.

```fasm
shmget 0, 4096, 1666o
```

### shmat

`shmat shmid, shmaddr, shmflg` · syscall `30` · [`srcs/30.inc`](../srcs/30.inc)

Attaches a shared memory segment.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `shmid` | `rdi` | value | segment id |
| `shmaddr` | `rsi` | pointer | address, `0` = kernel chooses |
| `shmflg` | `rdx` | value | flags |

**Returns:** `rax` = address, or `-errno`.

```fasm
shmat rbx, 0, 0
```

### shmctl

`shmctl shmid, cmd, buf` · syscall `31` · [`srcs/31.inc`](../srcs/31.inc)

Controls a shared memory segment.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `shmid` | `rdi` | value | segment id |
| `cmd` | `rsi` | value | `0` IPC_RMID, `2` IPC_STAT |
| `buf` | `rdx` | pointer | `struct shmid_ds` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
shmctl rbx, 0, 0
```

### dup

`dup fd` · syscall `32` · [`srcs/32.inc`](../srcs/32.inc)

Duplicates a descriptor.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |

**Returns:** `rax` = new file descriptor, or `-errno`.

```fasm
dup rbx
```

### dup2

`dup2 oldfd, newfd` · syscall `33` · [`srcs/33.inc`](../srcs/33.inc)

Duplicates a descriptor onto a given number.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `oldfd` | `rdi` | value | source descriptor |
| `newfd` | `rsi` | value | target descriptor |

**Returns:** `rax` = `newfd`, or `-errno`.

```fasm
dup2 rbx, 1
```

### nanosleep

`nanosleep req, rem` · syscall `35` · [`srcs/35.inc`](../srcs/35.inc)

Sleeps with nanosecond resolution.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `req` | `rdi` | pointer | `struct timespec` to sleep |
| `rem` | `rsi` | pointer | remaining time, `0` = none |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
nanosleep ts, 0
```

### getitimer

`getitimer which, value` · syscall `36` · [`srcs/36.inc`](../srcs/36.inc)

Reads an interval timer.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `which` | `rdi` | value | `0` REAL, `1` VIRTUAL, `2` PROF |
| `value` | `rsi` | pointer | `struct itimerval` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
getitimer 0, itv
```

### alarm

`alarm seconds` · syscall `37` · [`srcs/37.inc`](../srcs/37.inc)

Schedules `SIGALRM`.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `seconds` | `rdi` | value | seconds, `0` cancels |

**Returns:** `rax` = seconds left on the previous alarm.

```fasm
alarm 5
```

### setitimer

`setitimer which, value, ovalue` · syscall `38` · [`srcs/38.inc`](../srcs/38.inc)

Sets an interval timer.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `which` | `rdi` | value | `0` REAL, `1` VIRTUAL, `2` PROF |
| `value` | `rsi` | pointer | new `struct itimerval` |
| `ovalue` | `rdx` | pointer | old value, `0` = none |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
setitimer 0, itv, 0
```

### getpid

`getpid` · syscall `39` · [`srcs/39.inc`](../srcs/39.inc)

Gets the process id.

**Returns:** `rax` = the id (never fails).

```fasm
getpid
```

### sendfile

`sendfile out_fd, in_fd, offset, count` · syscall `40` · [`srcs/40.inc`](../srcs/40.inc)

Copies data between descriptors inside the kernel.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `out_fd` | `rdi` | value | destination descriptor |
| `in_fd` | `rsi` | value | source descriptor |
| `offset` | `rdx` | pointer | input offset pointer, `0` = current |
| `count` | `r10` | value | bytes to copy |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
sendfile 1, rbx, 0, 4096
```

### socket

`socket family, type, protocol` · syscall `41` · [`srcs/41.inc`](../srcs/41.inc)

Creates a socket.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `family` | `rdi` | value | `2` AF_INET, `10` AF_INET6, `1` AF_UNIX |
| `type` | `rsi` | value | `1` STREAM, `2` DGRAM (OR `SOCK_*` flags) |
| `protocol` | `rdx` | value | protocol, `0` = default |

**Returns:** `rax` = new file descriptor, or `-errno`.

```fasm
socket 2, 1, 0
```

### connect

`connect fd, addr, addrlen` · syscall `42` · [`srcs/42.inc`](../srcs/42.inc)

Connects a socket.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | socket |
| `addr` | `rsi` | pointer | `struct sockaddr` |
| `addrlen` | `rdx` | value | size of the address |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
connect rbx, addr, 16
```

### accept

`accept fd, addr, addrlen` · syscall `43` · [`srcs/43.inc`](../srcs/43.inc)

Accepts a connection.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | listening socket |
| `addr` | `rsi` | pointer | peer address, `0` = ignore |
| `addrlen` | `rdx` | pointer | in/out size, `0` = ignore |

**Returns:** `rax` = new file descriptor, or `-errno`.

```fasm
accept rbx, 0, 0
```

### sendto

`sendto fd, buf, len, flags, addr, addrlen` · syscall `44` · [`srcs/44.inc`](../srcs/44.inc)

Sends a message on a socket.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | socket |
| `buf` | `rsi` | pointer | data |
| `len` | `rdx` | value | length |
| `flags` | `r10` | value | `MSG_*` |
| `addr` | `r8` | pointer | destination, `0` = connected |
| `addrlen` | `r9` | value | size of the address |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
sendto rbx, msg, msg_len, 0, addr, 16
```

### recvfrom

`recvfrom fd, buf, len, flags, addr, addrlen` · syscall `45` · [`srcs/45.inc`](../srcs/45.inc)

Receives a message from a socket.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | socket |
| `buf` | `rsi` | pointer | destination |
| `len` | `rdx` | value | length |
| `flags` | `r10` | value | `MSG_*` |
| `addr` | `r8` | pointer | source address, `0` = ignore |
| `addrlen` | `r9` | pointer | in/out size, `0` = ignore |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
recvfrom rbx, buf, 256, 0, 0, 0
```

### sendmsg

`sendmsg fd, msg, flags` · syscall `46` · [`srcs/46.inc`](../srcs/46.inc)

Sends a message using `msghdr`.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | socket |
| `msg` | `rsi` | pointer | `struct msghdr` |
| `flags` | `rdx` | value | `MSG_*` |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
sendmsg rbx, mh, 0
```

### recvmsg

`recvmsg fd, msg, flags` · syscall `47` · [`srcs/47.inc`](../srcs/47.inc)

Receives a message using `msghdr`.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | socket |
| `msg` | `rsi` | pointer | `struct msghdr` |
| `flags` | `rdx` | value | `MSG_*` |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
recvmsg rbx, mh, 0
```

### shutdown

`shutdown fd, how` · syscall `48` · [`srcs/48.inc`](../srcs/48.inc)

Shuts down part of a connection.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | socket |
| `how` | `rsi` | value | `0` RD, `1` WR, `2` RDWR |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
shutdown rbx, 2
```

### bind

`bind fd, addr, addrlen` · syscall `49` · [`srcs/49.inc`](../srcs/49.inc)

Binds a socket to an address.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | socket |
| `addr` | `rsi` | pointer | `struct sockaddr` |
| `addrlen` | `rdx` | value | size of the address |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
bind rbx, addr, 16
```

### listen

`listen fd, backlog` · syscall `50` · [`srcs/50.inc`](../srcs/50.inc)

Marks a socket as passive.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | socket |
| `backlog` | `rsi` | value | queue length |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
listen rbx, 128
```

### getsockname

`getsockname fd, addr, addrlen` · syscall `51` · [`srcs/51.inc`](../srcs/51.inc)

Gets the local address.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | socket |
| `addr` | `rsi` | pointer | address buffer |
| `addrlen` | `rdx` | pointer | in/out size |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
getsockname rbx, addr, alen
```

### getpeername

`getpeername fd, addr, addrlen` · syscall `52` · [`srcs/52.inc`](../srcs/52.inc)

Gets the peer address.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | socket |
| `addr` | `rsi` | pointer | address buffer |
| `addrlen` | `rdx` | pointer | in/out size |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
getpeername rbx, addr, alen
```

### socketpair

`socketpair family, type, protocol, sv` · syscall `53` · [`srcs/53.inc`](../srcs/53.inc)

Creates a pair of connected sockets.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `family` | `rdi` | value | domain, usually `1` AF_UNIX |
| `type` | `rsi` | value | socket type |
| `protocol` | `rdx` | value | protocol |
| `sv` | `r10` | pointer | two 32-bit descriptors |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
socketpair 1, 1, 0, fds
```

### setsockopt

`setsockopt fd, level, optname, optval, optlen` · syscall `54` · [`srcs/54.inc`](../srcs/54.inc)

Sets a socket option.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | socket |
| `level` | `rsi` | value | `1` SOL_SOCKET, `6` IPPROTO_TCP |
| `optname` | `rdx` | value | option |
| `optval` | `r10` | pointer | value |
| `optlen` | `r8` | value | size of the value |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
setsockopt rbx, 1, 2, one, 4
```

### getsockopt

`getsockopt fd, level, optname, optval, optlen` · syscall `55` · [`srcs/55.inc`](../srcs/55.inc)

Gets a socket option.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | socket |
| `level` | `rsi` | value | level |
| `optname` | `rdx` | value | option |
| `optval` | `r10` | pointer | value buffer |
| `optlen` | `r8` | pointer | in/out size |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
getsockopt rbx, 1, 4, buf, alen
```

### clone

`clone flags, stack, ptid, ctid, tls` · syscall `56` · [`srcs/56.inc`](../srcs/56.inc)

Creates a child process or thread.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `flags` | `rdi` | value | `CLONE_*` flags |
| `stack` | `rsi` | pointer | child stack top, `0` = share |
| `ptid` | `rdx` | pointer | parent tid pointer |
| `ctid` | `r10` | pointer | child tid pointer |
| `tls` | `r8` | value | TLS value |

**Returns:** `rax` = child tid in the parent, `0` in the child, or `-errno`.

```fasm
clone 11h, 0, 0, 0, 0
```

### fork

`fork` · syscall `57` · [`srcs/57.inc`](../srcs/57.inc)

Creates a child process.

**Returns:** `rax` = child pid in the parent, `0` in the child, or `-errno`.

```fasm
fork
```

### vfork

`vfork` · syscall `58` · [`srcs/58.inc`](../srcs/58.inc)

Creates a child that shares memory until it execs or exits.

**Returns:** `rax` = child pid in the parent, `0` in the child, or `-errno`.

```fasm
vfork
```

### execve

`execve file, argv, envp` · syscall `59` · [`srcs/59.inc`](../srcs/59.inc)

Executes a program.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `file` | `rdi` | pointer | path of the program |
| `argv` | `rsi` | pointer | NULL-terminated argument pointers |
| `envp` | `rdx` | pointer | NULL-terminated environment pointers |

**Returns:** does not return on success, `-errno` on failure.

```fasm
execve path, argv, envp
```

### exit

`exit code` · syscall `60` · [`srcs/60.inc`](../srcs/60.inc)

Terminates the calling thread.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `code` | `rdi` | value | exit status, omitted = `0` |

**Returns:** does not return.

```fasm
exit 1
```

### wait4

`wait4 pid, stat_addr, options, ru` · syscall `61` · [`srcs/61.inc`](../srcs/61.inc)

Waits for a child process.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `pid` | `rdi` | value | `-1` = any child |
| `stat_addr` | `rsi` | pointer | status, `0` = ignore |
| `options` | `rdx` | value | `1` WNOHANG, `2` WUNTRACED |
| `ru` | `r10` | pointer | `struct rusage`, `0` = ignore |

**Returns:** `rax` = pid of the child, or `-errno`.

```fasm
wait4 -1, status, 0, 0
```

### kill

`kill pid, sig` · syscall `62` · [`srcs/62.inc`](../srcs/62.inc)

Sends a signal.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `pid` | `rdi` | value | process id |
| `sig` | `rsi` | value | signal number |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
kill rbx, 15
```

### uname

`uname buf` · syscall `63` · [`srcs/63.inc`](../srcs/63.inc)

Gets system information.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `buf` | `rdi` | pointer | `struct utsname` (390 bytes) |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
uname buf
```

### fcntl

`fcntl fd, cmd, arg` · syscall `72` · [`srcs/72.inc`](../srcs/72.inc)

Manipulates a descriptor.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |
| `cmd` | `rsi` | value | command |
| `arg` | `rdx` | value | argument |

**Returns:** `rax` = result, or `-errno`.

```fasm
fcntl rbx, 4, 800h
```

### flock

`flock fd, cmd` · syscall `73` · [`srcs/73.inc`](../srcs/73.inc)

Applies an advisory lock.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |
| `cmd` | `rsi` | value | `1` SH, `2` EX, `8` UN (OR `4` NB) |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
flock rbx, 2
```

### fsync

`fsync fd` · syscall `74` · [`srcs/74.inc`](../srcs/74.inc)

Flushes a file to storage.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
fsync rbx
```

### fdatasync

`fdatasync fd` · syscall `75` · [`srcs/75.inc`](../srcs/75.inc)

Flushes file data to storage.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
fdatasync rbx
```

### truncate

`truncate path, length` · syscall `76` · [`srcs/76.inc`](../srcs/76.inc)

Truncates a file by path.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `path` | `rdi` | pointer | path |
| `length` | `rsi` | value | new length |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
truncate path, 0
```

### ftruncate

`ftruncate fd, length` · syscall `77` · [`srcs/77.inc`](../srcs/77.inc)

Truncates a file by descriptor.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |
| `length` | `rsi` | value | new length |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
ftruncate rbx, 0
```

### getdents

`getdents fd, dirent, count` · syscall `78` · [`srcs/78.inc`](../srcs/78.inc)

Reads directory entries (legacy format).

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | directory descriptor |
| `dirent` | `rsi` | pointer | buffer |
| `count` | `rdx` | value | buffer size |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
getdents rbx, buf, 4096
```

### getcwd

`getcwd buf, size` · syscall `79` · [`srcs/79.inc`](../srcs/79.inc)

Gets the current directory.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `buf` | `rdi` | pointer | buffer |
| `size` | `rsi` | value | buffer size |

**Returns:** `rax` = length including NUL, or `-errno`.

```fasm
getcwd buf, 256
```

### chdir

`chdir path` · syscall `80` · [`srcs/80.inc`](../srcs/80.inc)

Changes the current directory.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `path` | `rdi` | pointer | path |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
chdir path
```

### fchdir

`fchdir fd` · syscall `81` · [`srcs/81.inc`](../srcs/81.inc)

Changes the current directory by descriptor.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | directory descriptor |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
fchdir rbx
```

### rename

`rename old, new` · syscall `82` · [`srcs/82.inc`](../srcs/82.inc)

Renames a file.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `old` | `rdi` | pointer | old path |
| `new` | `rsi` | pointer | new path |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
rename path, path2
```

### mkdir

`mkdir path, mode` · syscall `83` · [`srcs/83.inc`](../srcs/83.inc)

Creates a directory.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `path` | `rdi` | pointer | path |
| `mode` | `rsi` | value | permission bits |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
mkdir path, 755o
```

### rmdir

`rmdir path` · syscall `84` · [`srcs/84.inc`](../srcs/84.inc)

Removes an empty directory.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `path` | `rdi` | pointer | path |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
rmdir path
```

### creat

`creat path, mode` · syscall `85` · [`srcs/85.inc`](../srcs/85.inc)

Creates or truncates a file.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `path` | `rdi` | pointer | path |
| `mode` | `rsi` | value | permission bits |

**Returns:** `rax` = new file descriptor, or `-errno`.

```fasm
creat path, 644o
```

### link

`link old, new` · syscall `86` · [`srcs/86.inc`](../srcs/86.inc)

Creates a hard link.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `old` | `rdi` | pointer | existing path |
| `new` | `rsi` | pointer | new path |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
link path, path2
```

### unlink

`unlink path` · syscall `87` · [`srcs/87.inc`](../srcs/87.inc)

Removes a name.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `path` | `rdi` | pointer | path |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
unlink path
```

### symlink

`symlink target, linkpath` · syscall `88` · [`srcs/88.inc`](../srcs/88.inc)

Creates a symbolic link.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `target` | `rdi` | pointer | link contents |
| `linkpath` | `rsi` | pointer | path of the link |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
symlink path, path2
```

### readlink

`readlink path, buf, bufsiz` · syscall `89` · [`srcs/89.inc`](../srcs/89.inc)

Reads a symbolic link.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `path` | `rdi` | pointer | path of the link |
| `buf` | `rsi` | pointer | destination |
| `bufsiz` | `rdx` | value | buffer size |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
readlink path, buf, 256
```

### chmod

`chmod file, mode` · syscall `90` · [`srcs/90.inc`](../srcs/90.inc)

Changes permissions by path.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `file` | `rdi` | pointer | path |
| `mode` | `rsi` | value | permission bits |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
chmod path, 755o
```

### fchmod

`fchmod fd, mode` · syscall `91` · [`srcs/91.inc`](../srcs/91.inc)

Changes permissions by descriptor.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |
| `mode` | `rsi` | value | permission bits |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
fchmod rbx, 644o
```

### chown

`chown file, user, group` · syscall `92` · [`srcs/92.inc`](../srcs/92.inc)

Changes ownership by path.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `file` | `rdi` | pointer | path |
| `user` | `rsi` | value | uid, `-1` = keep |
| `group` | `rdx` | value | gid, `-1` = keep |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
chown path, 1000, 1000
```

### fchown

`fchown fd, user, group` · syscall `93` · [`srcs/93.inc`](../srcs/93.inc)

Changes ownership by descriptor.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |
| `user` | `rsi` | value | uid, `-1` = keep |
| `group` | `rdx` | value | gid, `-1` = keep |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
fchown rbx, 1000, -1
```

### lchown

`lchown file, user, group` · syscall `94` · [`srcs/94.inc`](../srcs/94.inc)

Changes ownership without following a final symlink.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `file` | `rdi` | pointer | path |
| `user` | `rsi` | value | uid, `-1` = keep |
| `group` | `rdx` | value | gid, `-1` = keep |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
lchown path, 0, 0
```

### umask

`umask mask` · syscall `95` · [`srcs/95.inc`](../srcs/95.inc)

Sets the file creation mask.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `mask` | `rdi` | value | new mask |

**Returns:** `rax` = previous mask (never fails).

```fasm
umask 22o
```

### gettimeofday

`gettimeofday tv, tz` · syscall `96` · [`srcs/96.inc`](../srcs/96.inc)

Gets the time of day.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `tv` | `rdi` | pointer | `struct timeval` |
| `tz` | `rsi` | pointer | timezone, `0` = ignore |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
gettimeofday tvbuf, 0
```

### getrlimit

`getrlimit resource, rlim` · syscall `97` · [`srcs/97.inc`](../srcs/97.inc)

Gets a resource limit.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `resource` | `rdi` | value | `RLIMIT_*` |
| `rlim` | `rsi` | pointer | `struct rlimit` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
getrlimit 7, rl
```

### getrusage

`getrusage who, ru` · syscall `98` · [`srcs/98.inc`](../srcs/98.inc)

Gets resource usage.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `who` | `rdi` | value | `0` SELF, `-1` CHILDREN |
| `ru` | `rsi` | pointer | `struct rusage` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
getrusage 0, buf
```

### sysinfo

`sysinfo info` · syscall `99` · [`srcs/99.inc`](../srcs/99.inc)

Gets system statistics.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `info` | `rdi` | pointer | `struct sysinfo` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
sysinfo buf
```

### times

`times tbuf` · syscall `100` · [`srcs/100.inc`](../srcs/100.inc)

Gets process times.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `tbuf` | `rdi` | pointer | `struct tms`, `0` = ignore |

**Returns:** `rax` = elapsed clock ticks, or `-errno`.

```fasm
times buf
```

### ptrace

`ptrace request, pid, addr, data` · syscall `101` · [`srcs/101.inc`](../srcs/101.inc)

Traces a process.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `request` | `rdi` | value | `PTRACE_*` request |
| `pid` | `rsi` | value | target pid |
| `addr` | `rdx` | value | address |
| `data` | `r10` | value | data |

**Returns:** `rax` = result, or `-errno`.

```fasm
ptrace 0, 0, 0, 0
```

### getuid

`getuid` · syscall `102` · [`srcs/102.inc`](../srcs/102.inc)

Gets the real user id.

**Returns:** `rax` = the id (never fails).

```fasm
getuid
```

### syslog

`syslog type, buf, len` · syscall `103` · [`srcs/103.inc`](../srcs/103.inc)

Reads the kernel log.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `type` | `rdi` | value | action, `3` = read all, `10` = buffer size |
| `buf` | `rsi` | pointer | buffer |
| `len` | `rdx` | value | length |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
syslog 3, buf, 4096
```

### getgid

`getgid` · syscall `104` · [`srcs/104.inc`](../srcs/104.inc)

Gets the real group id.

**Returns:** `rax` = the id (never fails).

```fasm
getgid
```

### setuid

`setuid uid` · syscall `105` · [`srcs/105.inc`](../srcs/105.inc)

Sets the user id.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `uid` | `rdi` | value | user id |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
setuid 1000
```

### setgid

`setgid gid` · syscall `106` · [`srcs/106.inc`](../srcs/106.inc)

Sets the group id.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `gid` | `rdi` | value | group id |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
setgid 1000
```

### geteuid

`geteuid` · syscall `107` · [`srcs/107.inc`](../srcs/107.inc)

Gets the effective user id.

**Returns:** `rax` = the id (never fails).

```fasm
geteuid
```

### getegid

`getegid` · syscall `108` · [`srcs/108.inc`](../srcs/108.inc)

Gets the effective group id.

**Returns:** `rax` = the id (never fails).

```fasm
getegid
```

### setpgid

`setpgid pid, pgid` · syscall `109` · [`srcs/109.inc`](../srcs/109.inc)

Sets the process group.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `pid` | `rdi` | value | process, `0` = self |
| `pgid` | `rsi` | value | group, `0` = same as pid |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
setpgid 0, 0
```

### getppid

`getppid` · syscall `110` · [`srcs/110.inc`](../srcs/110.inc)

Gets the parent process id.

**Returns:** `rax` = the id (never fails).

```fasm
getppid
```

### getpgrp

`getpgrp` · syscall `111` · [`srcs/111.inc`](../srcs/111.inc)

Gets the process group id.

**Returns:** `rax` = the id (never fails).

```fasm
getpgrp
```

### setsid

`setsid` · syscall `112` · [`srcs/112.inc`](../srcs/112.inc)

Creates a new session.

**Returns:** `rax` = session id, or `-errno`.

```fasm
setsid
```

### setreuid

`setreuid ruid, euid` · syscall `113` · [`srcs/113.inc`](../srcs/113.inc)

Sets real and effective user ids.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `ruid` | `rdi` | value | real uid, `-1` = keep |
| `euid` | `rsi` | value | effective uid, `-1` = keep |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
setreuid -1, 1000
```

### setregid

`setregid rgid, egid` · syscall `114` · [`srcs/114.inc`](../srcs/114.inc)

Sets real and effective group ids.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `rgid` | `rdi` | value | real gid, `-1` = keep |
| `egid` | `rsi` | value | effective gid, `-1` = keep |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
setregid -1, 1000
```

### getpgid

`getpgid pid` · syscall `121` · [`srcs/121.inc`](../srcs/121.inc)

Gets a process group id.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `pid` | `rdi` | value | process, `0` = self |

**Returns:** `rax` = result, or `-errno`.

```fasm
getpgid 0
```

### getsid

`getsid pid` · syscall `124` · [`srcs/124.inc`](../srcs/124.inc)

Gets a session id.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `pid` | `rdi` | value | process, `0` = self |

**Returns:** `rax` = result, or `-errno`.

```fasm
getsid 0
```

### sigaltstack

`sigaltstack uss, uoss` · syscall `131` · [`srcs/131.inc`](../srcs/131.inc)

Sets or gets the alternate signal stack.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `uss` | `rdi` | pointer | new `stack_t`, `0` = query |
| `uoss` | `rsi` | pointer | old `stack_t`, `0` = ignore |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
sigaltstack sstk, 0
```

### prctl

`prctl option, arg2, arg3, arg4, arg5` · syscall `157` · [`srcs/157.inc`](../srcs/157.inc)

Process control.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `option` | `rdi` | value | `PR_*` option |
| `arg2` | `rsi` | value | argument 2 |
| `arg3` | `rdx` | value | argument 3 |
| `arg4` | `r10` | value | argument 4 |
| `arg5` | `r8` | value | argument 5 |

**Returns:** `rax` = result, or `-errno`.

```fasm
prctl 15, name, 0, 0, 0
```

### arch_prctl

`arch_prctl code, addr` · syscall `158` · [`srcs/158.inc`](../srcs/158.inc)

Sets architecture-specific thread state.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `code` | `rdi` | value | `1002h` SET_FS, `1001h` SET_GS, `1003h` GET_FS |
| `addr` | `rsi` | value | address |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
arch_prctl 1002h, tls
```

### setrlimit

`setrlimit resource, rlim` · syscall `160` · [`srcs/160.inc`](../srcs/160.inc)

Sets a resource limit.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `resource` | `rdi` | value | `RLIMIT_*` |
| `rlim` | `rsi` | pointer | `struct rlimit` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
setrlimit 7, rl
```

### chroot

`chroot path` · syscall `161` · [`srcs/161.inc`](../srcs/161.inc)

Changes the root directory.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `path` | `rdi` | pointer | path |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
chroot path
```

### sync

`sync` · syscall `162` · [`srcs/162.inc`](../srcs/162.inc)

Flushes all filesystems.

**Returns:** `rax` = `0`.

```fasm
sync
```

### mount

`mount dev_name, dir_name, type, flags, data` · syscall `165` · [`srcs/165.inc`](../srcs/165.inc)

Mounts a filesystem.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `dev_name` | `rdi` | pointer | source |
| `dir_name` | `rsi` | pointer | target |
| `type` | `rdx` | pointer | filesystem type |
| `flags` | `r10` | value | `MS_*` flags |
| `data` | `r8` | pointer | filesystem options, `0` = none |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
mount path, path2, fstype, 0, 0
```

### umount2

`umount2 target, flags` · syscall `166` · [`srcs/166.inc`](../srcs/166.inc)

Unmounts a filesystem.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `target` | `rdi` | pointer | mount point |
| `flags` | `rsi` | value | `MNT_*` flags |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
umount2 path, 0
```

### gettid

`gettid` · syscall `186` · [`srcs/186.inc`](../srcs/186.inc)

Gets the thread id.

**Returns:** `rax` = the id (never fails).

```fasm
gettid
```

### tkill

`tkill tid, sig` · syscall `200` · [`srcs/200.inc`](../srcs/200.inc)

Sends a signal to a thread.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `tid` | `rdi` | value | thread id |
| `sig` | `rsi` | value | signal number |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
tkill rbx, 15
```

### time

`time tloc` · syscall `201` · [`srcs/201.inc`](../srcs/201.inc)

Gets the time in seconds.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `tloc` | `rdi` | pointer | where to store the time, `0` = none |

**Returns:** `rax` = seconds since the epoch.

```fasm
time 0
```

### futex

`futex uaddr, op, val, utime, uaddr2, val3` · syscall `202` · [`srcs/202.inc`](../srcs/202.inc)

Fast user-space locking.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `uaddr` | `rdi` | pointer | futex word |
| `op` | `rsi` | value | `0` WAIT, `1` WAKE (OR `80h` PRIVATE) |
| `val` | `rdx` | value | value |
| `utime` | `r10` | pointer | timeout, `0` = none |
| `uaddr2` | `r8` | pointer | second futex word |
| `val3` | `r9` | value | value 3 |

**Returns:** `rax` = result, or `-errno`.

```fasm
futex lk, 81h, 1, 0, 0, 0
```

### epoll_create

`epoll_create size` · syscall `213` · [`srcs/213.inc`](../srcs/213.inc)

Creates an epoll instance.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `size` | `rdi` | value | ignored hint, must be above `0` |

**Returns:** `rax` = new file descriptor, or `-errno`.

```fasm
epoll_create 1
```

### getdents64

`getdents64 fd, dirent, count` · syscall `217` · [`srcs/217.inc`](../srcs/217.inc)

Reads directory entries.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | directory descriptor |
| `dirent` | `rsi` | pointer | buffer |
| `count` | `rdx` | value | buffer size |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
getdents64 rbx, buf, 4096
```

### set_tid_address

`set_tid_address tidptr` · syscall `218` · [`srcs/218.inc`](../srcs/218.inc)

Sets the `clear_child_tid` address.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `tidptr` | `rdi` | pointer | address cleared on thread exit |

**Returns:** `rax` = thread id.

```fasm
set_tid_address tidv
```

### clock_gettime

`clock_gettime clk, tp` · syscall `228` · [`srcs/228.inc`](../srcs/228.inc)

Gets a clock value.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `clk` | `rdi` | value | `0` REALTIME, `1` MONOTONIC |
| `tp` | `rsi` | pointer | `struct timespec` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
clock_gettime 1, ts
```

### clock_getres

`clock_getres clk, tp` · syscall `229` · [`srcs/229.inc`](../srcs/229.inc)

Gets a clock resolution.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `clk` | `rdi` | value | clock id |
| `tp` | `rsi` | pointer | `struct timespec`, `0` = ignore |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
clock_getres 1, ts
```

### clock_nanosleep

`clock_nanosleep clk, flags, rqtp, rmtp` · syscall `230` · [`srcs/230.inc`](../srcs/230.inc)

Sleeps on a given clock.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `clk` | `rdi` | value | clock id |
| `flags` | `rsi` | value | `1` = absolute time |
| `rqtp` | `rdx` | pointer | requested time |
| `rmtp` | `r10` | pointer | remaining time, `0` = none |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
clock_nanosleep 1, 0, ts, 0
```

### exit_group

`exit_group code` · syscall `231` · [`srcs/231.inc`](../srcs/231.inc)

Terminates every thread of the process.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `code` | `rdi` | value | exit status, omitted = `0` |

**Returns:** does not return.

```fasm
exit_group 1
```

### epoll_wait

`epoll_wait epfd, events, maxevents, timeout` · syscall `232` · [`srcs/232.inc`](../srcs/232.inc)

Waits for epoll events.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `epfd` | `rdi` | value | epoll descriptor |
| `events` | `rsi` | pointer | `struct epoll_event` array |
| `maxevents` | `rdx` | value | array size |
| `timeout` | `r10` | value | milliseconds, `-1` = infinite |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
epoll_wait rbx, evs, 16, -1
```

### epoll_ctl

`epoll_ctl epfd, op, fd, event` · syscall `233` · [`srcs/233.inc`](../srcs/233.inc)

Controls an epoll instance.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `epfd` | `rdi` | value | epoll descriptor |
| `op` | `rsi` | value | `1` ADD, `2` DEL, `3` MOD |
| `fd` | `rdx` | value | target descriptor |
| `event` | `r10` | pointer | `struct epoll_event` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
epoll_ctl rbx, 1, r12, ev
```

### tgkill

`tgkill tgid, tid, sig` · syscall `234` · [`srcs/234.inc`](../srcs/234.inc)

Sends a signal to a thread of a group.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `tgid` | `rdi` | value | thread group id |
| `tid` | `rsi` | value | thread id |
| `sig` | `rdx` | value | signal number |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
tgkill rbx, rbp, 15
```

### openat

`openat dfd, file, flags, mode` · syscall `257` · [`srcs/257.inc`](../srcs/257.inc)

Opens a file relative to a directory.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | directory descriptor, `-100` = current directory |
| `file` | `rsi` | pointer | path |
| `flags` | `rdx` | value | `O_*` flags |
| `mode` | `r10` | value | permission bits |

**Returns:** `rax` = new file descriptor, or `-errno`.

```fasm
openat -100, path, 0, 0
```

### mkdirat

`mkdirat dfd, path, mode` · syscall `258` · [`srcs/258.inc`](../srcs/258.inc)

Creates a directory relative to a directory.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | directory descriptor |
| `path` | `rsi` | pointer | path |
| `mode` | `rdx` | value | permission bits |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
mkdirat -100, path, 755o
```

### newfstatat

`newfstatat dfd, file, buf, flag` · syscall `262` · [`srcs/262.inc`](../srcs/262.inc)

Gets file status relative to a directory.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | directory descriptor |
| `file` | `rsi` | pointer | path |
| `buf` | `rdx` | pointer | `struct stat` |
| `flag` | `r10` | value | `100h` = `AT_SYMLINK_NOFOLLOW` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
newfstatat -100, path, sbuf, 0
```

### unlinkat

`unlinkat dfd, path, flag` · syscall `263` · [`srcs/263.inc`](../srcs/263.inc)

Removes a name relative to a directory.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | directory descriptor |
| `path` | `rsi` | pointer | path |
| `flag` | `rdx` | value | `200h` = `AT_REMOVEDIR` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
unlinkat -100, path, 0
```

### renameat

`renameat olddfd, oldname, newdfd, newname` · syscall `264` · [`srcs/264.inc`](../srcs/264.inc)

Renames relative to directories.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `olddfd` | `rdi` | value | old directory descriptor |
| `oldname` | `rsi` | pointer | old path |
| `newdfd` | `rdx` | value | new directory descriptor |
| `newname` | `r10` | pointer | new path |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
renameat -100, path, -100, path2
```

### readlinkat

`readlinkat dfd, path, buf, bufsiz` · syscall `267` · [`srcs/267.inc`](../srcs/267.inc)

Reads a symbolic link relative to a directory.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | directory descriptor |
| `path` | `rsi` | pointer | path of the link |
| `buf` | `rdx` | pointer | destination |
| `bufsiz` | `r10` | value | buffer size |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
readlinkat -100, path, buf, 256
```

### fchmodat

`fchmodat dfd, file, mode` · syscall `268` · [`srcs/268.inc`](../srcs/268.inc)

Changes permissions relative to a directory.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | directory descriptor |
| `file` | `rsi` | pointer | path |
| `mode` | `rdx` | value | permission bits |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
fchmodat -100, path, 644o
```

### faccessat

`faccessat dfd, file, mode` · syscall `269` · [`srcs/269.inc`](../srcs/269.inc)

Checks permissions relative to a directory.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | directory descriptor |
| `file` | `rsi` | pointer | path |
| `mode` | `rdx` | value | access mode |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
faccessat -100, path, 4
```

### pselect6

`pselect6 n, inp, outp, exp, tsp, sig` · syscall `270` · [`srcs/270.inc`](../srcs/270.inc)

`select` with a timespec and signal mask.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `n` | `rdi` | value | highest descriptor + 1 |
| `inp` | `rsi` | pointer | read set |
| `outp` | `rdx` | pointer | write set |
| `exp` | `r10` | pointer | except set |
| `tsp` | `r8` | pointer | `struct timespec` |
| `sig` | `r9` | pointer | sigmask argument |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
pselect6 4, rset, 0, 0, 0, 0
```

### ppoll

`ppoll ufds, nfds, tsp, sigmask, sigsetsize` · syscall `271` · [`srcs/271.inc`](../srcs/271.inc)

`poll` with a timespec and signal mask.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `ufds` | `rdi` | pointer | array of `struct pollfd` |
| `nfds` | `rsi` | value | number of entries |
| `tsp` | `rdx` | pointer | `struct timespec`, `0` = infinite |
| `sigmask` | `r10` | pointer | signal mask, `0` = none |
| `sigsetsize` | `r8` | value | always `8` |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
ppoll pfds, 1, 0, 0, 8
```

### epoll_pwait

`epoll_pwait epfd, events, maxevents, timeout, sigmask, sigsetsize` · syscall `281` · [`srcs/281.inc`](../srcs/281.inc)

`epoll_wait` with a signal mask.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `epfd` | `rdi` | value | epoll descriptor |
| `events` | `rsi` | pointer | `struct epoll_event` array |
| `maxevents` | `rdx` | value | array size |
| `timeout` | `r10` | value | milliseconds |
| `sigmask` | `r8` | pointer | signal mask, `0` = none |
| `sigsetsize` | `r9` | value | always `8` |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
epoll_pwait rbx, evs, 16, -1, 0, 8
```

### eventfd

`eventfd count` · syscall `284` · [`srcs/284.inc`](../srcs/284.inc)

Creates an event descriptor.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `count` | `rdi` | value | initial counter |

**Returns:** `rax` = new file descriptor, or `-errno`.

```fasm
eventfd 0
```

### fallocate

`fallocate fd, mode, offset, len` · syscall `285` · [`srcs/285.inc`](../srcs/285.inc)

Preallocates file space.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |
| `mode` | `rsi` | value | mode |
| `offset` | `rdx` | value | offset |
| `len` | `r10` | value | length |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
fallocate rbx, 0, 0, 65536
```

### accept4

`accept4 fd, addr, addrlen, flags` · syscall `288` · [`srcs/288.inc`](../srcs/288.inc)

Accepts a connection with flags.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | listening socket |
| `addr` | `rsi` | pointer | peer address, `0` = ignore |
| `addrlen` | `rdx` | pointer | in/out size, `0` = ignore |
| `flags` | `r10` | value | `800h` NONBLOCK, `80000h` CLOEXEC |

**Returns:** `rax` = new file descriptor, or `-errno`.

```fasm
accept4 rbx, 0, 0, 80000h
```

### eventfd2

`eventfd2 count, flags` · syscall `290` · [`srcs/290.inc`](../srcs/290.inc)

Creates an event descriptor with flags.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `count` | `rdi` | value | initial counter |
| `flags` | `rsi` | value | `800h` NONBLOCK, `80000h` CLOEXEC |

**Returns:** `rax` = new file descriptor, or `-errno`.

```fasm
eventfd2 0, 80000h
```

### epoll_create1

`epoll_create1 flags` · syscall `291` · [`srcs/291.inc`](../srcs/291.inc)

Creates an epoll instance.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `flags` | `rdi` | value | `80000h` = `EPOLL_CLOEXEC` |

**Returns:** `rax` = new file descriptor, or `-errno`.

```fasm
epoll_create1 0
```

### dup3

`dup3 oldfd, newfd, flags` · syscall `292` · [`srcs/292.inc`](../srcs/292.inc)

Duplicates a descriptor with flags.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `oldfd` | `rdi` | value | source descriptor |
| `newfd` | `rsi` | value | target descriptor |
| `flags` | `rdx` | value | `80000h` = `O_CLOEXEC` |

**Returns:** `rax` = `newfd`, or `-errno`.

```fasm
dup3 rbx, 1, 0
```

### pipe2

`pipe2 fds, flags` · syscall `293` · [`srcs/293.inc`](../srcs/293.inc)

Creates a pipe with flags.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fds` | `rdi` | pointer | two 32-bit descriptors |
| `flags` | `rsi` | value | `800h` NONBLOCK, `80000h` CLOEXEC |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
pipe2 fds, 80000h
```

### prlimit64

`prlimit64 pid, resource, new_rlim, old_rlim` · syscall `302` · [`srcs/302.inc`](../srcs/302.inc)

Gets or sets a resource limit of a process.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `pid` | `rdi` | value | process, `0` = self |
| `resource` | `rsi` | value | `RLIMIT_*` |
| `new_rlim` | `rdx` | pointer | new limit, `0` = none |
| `old_rlim` | `r10` | pointer | old limit, `0` = none |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
prlimit64 0, 7, 0, rl
```

### renameat2

`renameat2 olddfd, oldname, newdfd, newname, flags` · syscall `316` · [`srcs/316.inc`](../srcs/316.inc)

Renames with flags.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `olddfd` | `rdi` | value | old directory descriptor |
| `oldname` | `rsi` | pointer | old path |
| `newdfd` | `rdx` | value | new directory descriptor |
| `newname` | `r10` | pointer | new path |
| `flags` | `r8` | value | `1` NOREPLACE, `2` EXCHANGE |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
renameat2 -100, path, -100, path2, 1
```

### getrandom

`getrandom buf, count, flags` · syscall `318` · [`srcs/318.inc`](../srcs/318.inc)

Gets random bytes.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `buf` | `rdi` | pointer | destination |
| `count` | `rsi` | value | bytes |
| `flags` | `rdx` | value | `1` NONBLOCK, `2` RANDOM |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
getrandom buf, 32, 0
```

### memfd_create

`memfd_create name, flags` · syscall `319` · [`srcs/319.inc`](../srcs/319.inc)

Creates an anonymous file.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `name` | `rdi` | pointer | debug name |
| `flags` | `rsi` | value | `1` CLOEXEC |

**Returns:** `rax` = new file descriptor, or `-errno`.

```fasm
memfd_create path, 1
```

### execveat

`execveat dfd, file, argv, envp, flags` · syscall `322` · [`srcs/322.inc`](../srcs/322.inc)

Executes a program relative to a directory.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | directory descriptor |
| `file` | `rsi` | pointer | path |
| `argv` | `rdx` | pointer | arguments |
| `envp` | `r10` | pointer | environment |
| `flags` | `r8` | value | `1000h` = `AT_EMPTY_PATH` |

**Returns:** does not return on success, `-errno` on failure.

```fasm
execveat -100, path, argv, envp, 0
```

### statx

`statx dfd, file, flags, mask, buffer` · syscall `332` · [`srcs/332.inc`](../srcs/332.inc)

Gets extended file status.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | directory descriptor |
| `file` | `rsi` | pointer | path |
| `flags` | `rdx` | value | `AT_*` flags |
| `mask` | `r10` | value | `STATX_*` mask, `7FFh` = basic stats |
| `buffer` | `r8` | pointer | `struct statx` (256 bytes) |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
statx -100, path, 0, 7FFh, sbuf
```

### io_uring_setup

`io_uring_setup entries, params` · syscall `425` · [`srcs/425.inc`](../srcs/425.inc)

Creates an io_uring instance.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `entries` | `rdi` | value | queue size |
| `params` | `rsi` | pointer | `struct io_uring_params` |

**Returns:** `rax` = new file descriptor, or `-errno`.

```fasm
io_uring_setup 8, params
```

### io_uring_enter

`io_uring_enter fd, to_submit, min_complete, flags, sig, sigsz` · syscall `426` · [`srcs/426.inc`](../srcs/426.inc)

Submits and waits for io_uring work.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | ring descriptor |
| `to_submit` | `rsi` | value | entries to submit |
| `min_complete` | `rdx` | value | completions to wait for |
| `flags` | `r10` | value | `1` GETEVENTS |
| `sig` | `r8` | pointer | signal mask, `0` = none |
| `sigsz` | `r9` | value | mask size |

**Returns:** `rax` = number of bytes, or `-errno`.

```fasm
io_uring_enter rbx, 1, 1, 1, 0, 0
```

### io_uring_register

`io_uring_register fd, opcode, arg, nr_args` · syscall `427` · [`srcs/427.inc`](../srcs/427.inc)

Registers resources with io_uring.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | ring descriptor |
| `opcode` | `rsi` | value | register opcode |
| `arg` | `rdx` | pointer | argument |
| `nr_args` | `r10` | value | number of entries |

**Returns:** `rax` = result, or `-errno`.

```fasm
io_uring_register rbx, 0, 0, 0
```

### clone3

`clone3 uargs, size` · syscall `435` · [`srcs/435.inc`](../srcs/435.inc)

Creates a child with extended arguments.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `uargs` | `rdi` | pointer | `struct clone_args` |
| `size` | `rsi` | value | size of the structure |

**Returns:** `rax` = child tid in the parent, `0` in the child, or `-errno`.

```fasm
clone3 cargs, 88
```

### faccessat2

`faccessat2 dfd, file, mode, flags` · syscall `439` · [`srcs/439.inc`](../srcs/439.inc)

Checks permissions with flags.

| Parameter | Register | Kind | Description |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | directory descriptor |
| `file` | `rsi` | pointer | path |
| `mode` | `rdx` | value | access mode |
| `flags` | `r10` | value | `AT_*` flags |

**Returns:** `rax` = `0` on success, `-errno` on failure.

```fasm
faccessat2 -100, path, 4, 0
```

---

## Complete examples

Each program below assembles with `fasm` as it is and runs on Linux x86-64.

### Hello, world

Writes a message and exits with code `0`.

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    print 1, msg, msg_len
    exit

segment readable writeable

msg db 'Hello, FLIB!', 10
msg_len = $ - msg
```

### Several buffers in one write

`print` with three pairs becomes a single `writev`.

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    print 1, a, a_len, b, b_len, c, c_len
    exit

segment readable writeable

a db 'one, '
a_len = $ - a
b db 'two, '
b_len = $ - b
c db 'three', 10
c_len = $ - c
```

### Print a file

Opens a file, loops with `read` and `print`, and closes it. `zreset` follows the loop label.

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    open path
    test rax, rax
    js fail
    mov rbx, rax
next:
    zreset
    read rbx, buf, 4096
    test rax, rax
    jle done
    print 1, buf, rax
    jmp next
done:
    close rbx
    exit
fail:
    zreset
    exit 1

segment readable writeable

path db '/etc/hostname', 0
buf  rb 4096
```

### Anonymous memory

Maps a page, writes into it, prints it and unmaps it.

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mmap 0, 4096, 3, 22h, -1, 0
    cmp rax, -4096
    ja fail
    mov rbx, rax
    mov dword [rbx], 'FLIB'
    mov byte [rbx+4], 10
    print 1, rbx, 5
    munmap rbx, 4096
    exit
fail:
    zreset
    exit 1
```

### Fork, exec and wait

The child runs `/bin/echo`, and the parent waits for it with `wait4`.

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    fork
    test rax, rax
    jnz parent
    execve prog, argv, envp
    exit 127
parent:
    zreset
    wait4 rax, status, 0, 0
    print 1, msg, msg_len
    exit

segment readable writeable

prog   db '/bin/echo', 0
arg1   db 'hello from the child', 0
argv   dq prog, arg1, 0
envp   dq 0
status dd 0
msg    db 'child finished', 10
msg_len = $ - msg
```

### TCP server on port 8080

Creates a socket, binds, listens and answers every connection with a small HTTP reply.

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    socket 2, 1, 0
    mov rbx, rax
    setsockopt rbx, 1, 2, one, 4
    bind rbx, addr, 16
    listen rbx, 16
serve:
    zreset
    accept rbx, 0, 0
    mov r12, rax
    print r12, reply, reply_len
    close r12
    jmp serve

segment readable writeable

addr  dw 2
      db 1Fh, 90h
      dd 0
      dq 0
one   dd 1
reply db 'HTTP/1.0 200 OK', 13, 10, 'Content-Length: 6', 13, 10, 13, 10, 'FLIB!', 10
reply_len = $ - reply
```
