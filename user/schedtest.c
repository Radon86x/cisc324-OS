#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// Base CPU work; n controls intensity
void compute_work(int n) {
  int i, j, k;
  volatile int dummy = 0;
  for (i = 0; i < n; i++) {
    for (j = 0; j < 3000000; j++) {
      for (k = 0; k < 100; k++) {
        dummy += k;
      }
    }
  }
}

// --- Different tasks (TODO-3) ---
void compute_short(void)  { compute_work(60);  }
void compute_medium(void) { compute_work(100); }
void compute_long(void)   { compute_work(140); }

int
main(int argc, char *argv[])
{
  int i, pid;
  int start_time, end_time;

#ifdef SCHEDULER_PBS
  printf("\n=== Priority-Based Scheduler Test ===\n");
#elif defined(SCHEDULER_FCFS)
// TODO-1: print proper FCFS banner
  printf("\n=== FCFS Scheduler Test ===\n");
#else
  printf("\n=== Round Robin Scheduler Selected By Default ===\n");
#endif

  // TODO-2: number of processes from user input (default 3)
  int nprocs = 3;
  if (argc > 1) {
    int m = atoi(argv[1]);
    if (m > 0) nprocs = m;
  }

#ifdef SCHEDULER_FCFS
  printf("Creating %d processes (FCFS ignores priority values)\n\n", nprocs);
#else
  printf("Creating %d processes with priorities derived from 60,30,0 pattern\n", nprocs);
  printf("Lower number = higher priority\n\n");
#endif

  sleep(10); // small sync to see cleaner timestamps

  for (i = 0; i < nprocs; i++) {
    pid = fork();
    if (pid < 0) {
      printf("Fork failed!\n");
      exit(1);
    }
    if (pid == 0) {
      // Child
      // Priority scheme (keeps PBS test working; harmless for FCFS/RR):
      int priority = 60 - (i * 30);
      if (priority < 0) priority = 0;
      setpriority(priority);

      sleep(10); // let all children get created

      start_time = uptime();
      printf("Process %d (priority %d, idx %d) started at tick %d\n",
             getpid(), priority, i, start_time);

      // Different tasks so FCFS "convoy effect" is visible
      // Rotate short/medium/long by index
      switch (i % 3) {
        case 0: compute_short();  break;
        case 1: compute_medium(); break;
        default: compute_long();  break;
      }

      end_time = uptime();
      int duration = end_time - start_time;
      printf("Process %d (priority %d, idx %d) finished at tick %d (took %d ticks)\n",
             getpid(), priority, i, end_time, duration);
      exit(0);
    }
    // brief stagger between forks, but creation order still reflects loop index
    sleep(5);
  }

  while (wait(0) != -1) { /* reap */ }
  printf("\n=== Test Complete ===\n");
  exit(0);
}
