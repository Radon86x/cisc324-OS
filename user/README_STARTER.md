# OS CISC 324 Assignment 1 

This folder contains **boilerplate templates** for the student assignment. Copy the files into your `xv6-riscv/user/` directory (or keep in a separate folder and copy them over) after you have installed the xv6-riscv OS in your machine by following the instruction given in **STUDENT_HANDOUT.md** document.

## Files
- `hello.c` — starter for a simple sanity program.
- `tree.c` — starter for a multi-process tree using `fork()` + `wait()`.
- `spin.c` — starter for CPU-bound workload.
- `sleeper.c` — starter for I/O-ish (sleeping) workload.
- `pinfo.c`, `pinfo.h` — **optional bonus** PCB viewer; requires adding a new syscall (`getpinfo`) and wiring kernel + user stubs.
- Your job is to complete the TODO sections within the source files.

## Build steps (summary)
1. Add user programs to `UPROGS` in `Makefile`, for example:
   ```
   $U/_hello\ 
   ... for other files
   ```
   Only add `_pinfo` if you completed the bonus syscall.
2. `make clean`
3. `make qemu`

## Bonus syscall (hint)
- Choose a syscall number in `kernel/syscall.h`.
- Declare `sys_getpinfo` in `kernel/sysproc.c`; implement helper in `kernel/proc.c`.
- Add to the syscall table in `kernel/syscall.c`.
- Add user stub: declare in `user/user.h` and add entry to `user/usys.pl`.
- Rebuild; then compile and run `pinfo`.

> If you are **not** doing the bonus, you can ignore `pinfo.c`/`pinfo.h` or just not add `_pinfo` to `UPROGS`.
