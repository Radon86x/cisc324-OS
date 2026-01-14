// hello.c — Part A sanity check
// TODOs:
// 1) Print "Hello from xv6" (or similar), maybe include your PID via getpid().
// 2) Exit cleanly with exit(0).

#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char **argv) {
  // TODO: print a greeting and optionally your PID.
  // Example (replace with your own message):
  printf("Hello from xv6! pid=%d\n", getpid());
  // TODO: Write your name on the screen
  printf("Mathieu Chretien\n");
  // TODO: exit(0);
  exit(0);
}
