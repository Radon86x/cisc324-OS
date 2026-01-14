// sleeper.c — Part B sleeping (I/O-ish) workload
// Requirements:
// - Repeatedly sleep(n) and print when waking up.
// - Accept optional args: number of iterations K and sleep duration n ticks.

#include "kernel/types.h"
#include "user/user.h"

static int a2i(const char *s) {
  int n = 0; int neg = 0;
  if (*s == '-') { neg = 1; s++; }
  while (*s >= '0' && *s <= '9') { n = n*10 + (*s - '0'); s++; }
  return neg ? -n : n;
}

int
main(int argc, char **argv) {
  int k = 10;    // iterations
  int dur = 20;  // ticks per sleep
  if (argc > 1) k = a2i(argv[1]);
  if (argc > 2) dur = a2i(argv[2]);

  for (int i = 0; i < k; i++) {
    // TODO: print a message that you are going to sleep (pid, iter, dur).
    printf("[sleeper] pid=%d iter=%d sleeping %d ticks\n", getpid(), i, dur);
    pause(dur);
    printf("[sleeper] pid=%d iter=%d woke up\n", getpid(), i);
    // TODO: print a message that you woke up.
  }
  printf("[sleeper] pid=%d done\n", getpid());
  exit(0);
}
