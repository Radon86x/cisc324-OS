# Assignment 1: Experimenting with Processes in xv6-riscv (an instructional operating system)

**Course:** Operating Systems- CISC 324  
**Weight:** 5% of final grade  
**Due:** Sept. 19, 2025

## Assignment coverage
- Understand **process creation** and parent–child relationships.
- Distinguish **multiprogramming** vs **multitasking**.
- Observe **process scheduling** in xv6.
- Responsible use of Gen AI tool
- (Optional, bonus) Implement a **PCB viewer** via a system call.

## Setup
1. Visit https://github.com/anwardr/CISC324-W25/blob/main/Labs/Lab2/install-xv6-riscv.md for configuring your platform and installing xv6-riscv operating system 
2. Run `make clean`.
3. Run `make qemu`.
4. Add your user programs in `user/`, re-run `make qemu`.

## Part A: Process Creation & Hierarchy
1. `hello.c`: print a greeting and exit (sanity check that you can add a program).
2. `tree.c`: use `fork()` to build a small process tree. Each process should print **PID** and **PPID**. Parents must `wait()`.

## Part B: Multiprogramming vs Multitasking
1. `spin.c`: CPU-bound loop that runs for a while and prints progress.
2. `sleeper.c`: repeatedly `pause(n)` and prints on wake-up.
3. Run them together to observe interleaving and time-sharing. Briefly explain in a document what you observe in terms process start and end timing, completion of processes, etc.

## Part C (Optional Bonus): PCB Viewer
- Add a syscall `getpinfo` that fills an array of small records with: **PID, PPID, state, name**.
- Write `pinfo.c` to call it and print a table.
- *Only attempt this if you are comfortable reading/modifying xv6 kernel code.*

## Use of Gen AI tool
- You are allowed to Gen AI tool such as ChatGPT, Gemini or other of your choice, but you must identify how you use it.
- You cannot blindly copy the whole assignment to seek for answer
- You have to report in a document what tool you used, what prompt you wrote, whether your prompt generated the desired outcome, and what follow-up prompt you wrote to refine your outcome. 

## Deliverables
- Source files: `hello.c`, `tree.c`, `spin.c`, `sleeper.c` (and optional `pinfo.c`, `pinfo.h`) after completing the expected modification.
- 1–2 page PDF report with:
  - Process tree diagram (Part A).
  - Observations from Part B.
  - (Optional) screenshot of `pinfo` output.

## Marking Scheme
- Part A: 30%
- Part B: 30%
- Report: 40%
- Bonus Part C: +10%

## Notes
- Rebuild xv6 after adding new programs.
- Add each program to the `UPROGS` list in `Makefile`.
- For the bonus, add `pinfo` only after you’ve wired the syscall; otherwise it won’t link/build.
