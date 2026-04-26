/* KLEE: Minimal semaphore stubs.
   libpthread is not built for KLEE — these declarations allow programs
   that #include <semaphore.h> to compile. Function symbols are resolved
   as externals by KLEE at link time. */

#ifndef _SEMAPHORE_H
#define _SEMAPHORE_H	1

#include <features.h>
#include <stddef.h>

typedef struct {
  unsigned int __val;
} sem_t;

__BEGIN_DECLS

extern int sem_init(sem_t *__sem, int __pshared, unsigned int __value);
extern int sem_destroy(sem_t *__sem);
extern int sem_wait(sem_t *__sem);
extern int sem_trywait(sem_t *__sem);
extern int sem_post(sem_t *__sem);
extern int sem_getvalue(sem_t *__restrict, int *__restrict);

__END_DECLS

#endif /* _SEMAPHORE_H */
