#ifndef _SPINLOCK_H_
#define _SPINLOCK_H_

// Mutual exclusion lock.
struct spinlock {
  uint locked;

  char *name;
  struct cpu *cpu;
};

#endif