// spin.c — Part B CPU-bound workload
// Requirements:
// - Run a busy loop to consume CPU for a while.
// - Optionally take an integer argument N controlling loop size.
// - Print progress or elapsed "ticks" using uptime().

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
  int loops = 2000000000; // TODO: tune default
  if (argc > 1) loops = a2i(argv[1]);

  // TODO: record start = uptime();
  int start = uptime();
  volatile unsigned long acc = 0;
  for (int i = 0; i < loops; i++) {
    acc += i; // prevent optimization
    if (i % (loops / 5 == 0 ? 1 : loops / 5) == 0) {
      printf("[spin] pid=%d progress i=%d\n", getpid(), i);
    }
    // optional: occasionally print progress
  }
  // TODO: record end = uptime(); print elapsed ticks and pid.
  // printf("spin pid=%d done\n", getpid());
   int end = uptime();
  printf("[spin] pid=%d done, elapsed=%d ticks\n", getpid(), end - start);

  exit(0);
}
