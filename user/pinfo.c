// pinfo.c — Optional Bonus Part C
// After wiring the getpinfo syscall, implement this program to:
// - allocate an array of struct pinfo
// - call getpinfo(array, max)
// - print a simple table of PID, PPID, STATE, NAME
//
// Build instructions:
// - Only add `_pinfo` to UPROGS after your syscall is wired, or build will fail.

#include "kernel/types.h"
#include "user/user.h"
#include "pinfo.h"

// Declare the syscall stub after you wire it in user/usys.pl and user/user.h:
// int getpinfo(struct pinfo *dst, int max);

static const char*
stname(int s) {
  // TODO: map your kernel's enum procstate values to strings.
  // The exact numbers/states depend on your xv6 version.
  switch (s) {
    case 0: return "UNUSED";
    case 1: return "SLEEPING";
    case 2: return "RUNNABLE";
    case 3: return "RUNNING";
    case 4: return "ZOMBIE";
    default: return "?";
  }
}

int
main(int argc, char **argv) {
  // TODO: choose a max consistent with NPROC in the kernel (e.g., 64)
  int max = 64;
  struct pinfo buf[64];

  // TODO: call getpinfo(buf, max);
  // int n = getpinfo(buf, max);
  int n = -1; // placeholder until syscall is wired

  if (n < 0) {
    printf("getpinfo not implemented or failed\n");
    exit(1);
  }

  printf("PID  PPID  STATE      NAME\n");
  for (int i = 0; i < n; i++) {
    if (!buf[i].inuse) continue;
    printf("%-4d %-5d %-10s %s\n",
           buf[i].pid, buf[i].ppid, stname(buf[i].state), buf[i].name);
  }
  exit(0);
}
