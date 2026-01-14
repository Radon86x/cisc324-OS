// pinfo.h — Optional Bonus Part C (student may modify)
// Define the user-facing struct for getpinfo() results.

#pragma once

#define PNAME_MAX 16  // matches xv6 proc name length

struct pinfo {
  int pid;           // process id
  int ppid;          // parent pid (0 if none)
  int state;         // kernel enum value; map to strings in user-space
  char name[PNAME_MAX];
  int inuse;         // 1 if valid slot, 0 otherwise
};
