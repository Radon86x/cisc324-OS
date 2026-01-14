// tree.c — Part A process hierarchy
// Requirements:
// - Use fork() to create a small process tree (e.g., parent -> two children; each child -> one grandchild).
// - Each process prints its PID and its parent PID (PPID).
// - Parents must wait() for all their children before exiting.
//
// Hints:
// - getpid() is available; PPID can be tracked by printing a variable in the parent before fork().
// - Call wait(0) in the parent as many times as needed to reap children.

#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char **argv) {

  int root_pid = getpid();
  printf("[root] pid=%d starting\n", root_pid);

  // child 1
  int c1 = fork();
  if (c1 == 0) {
    int mypid = getpid();
    printf("[child1] pid=%d ppid=%d\n", mypid, root_pid);

    int gc1 = fork();
    if (gc1 == 0) {
      int mypid_gc1 = getpid();
      printf("[grandchild1] pid=%d ppid=%d\n", mypid_gc1, mypid);
      exit(0);
    }
    wait(0); // child 1 waits for grandchild1
    exit(0);
  }
  wait(0); // root waits for child 1 (and its grandchild) to finish

  // child 2
  int c2 = fork();
  if (c2 == 0) {
    int mypid = getpid();
    printf("[child2] pid=%d ppid=%d\n", mypid, root_pid);

    int gc2 = fork();
    if (gc2 == 0) {
      int mypid_gc2 = getpid();
      printf("[grandchild2] pid=%d ppid=%d\n", mypid_gc2, mypid);
      exit(0);
    }
    wait(0); // child 2 waits for grandchild2
    exit(0);
  }
  wait(0); // root waits for child 2 and its grandchild

  printf("[root] pid=%d done\n", root_pid);
  exit(0);
}
