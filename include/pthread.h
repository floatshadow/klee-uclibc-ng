/* KLEE: Minimal pthread stubs.
   libpthread is not built for KLEE — these declarations allow programs
   that #include <pthread.h> to compile. Function symbols are resolved
   as externals by KLEE at link time. */

#ifndef _PTHREAD_H
#define _PTHREAD_H	1

#include <features.h>
#include <sched.h>
#include <time.h>
#include <stddef.h>

#define __need_sigset_t
#include <signal.h>

typedef unsigned long int pthread_t;

typedef struct {
  int __lock;
  unsigned int __nr;
} pthread_mutex_t;

typedef struct {
  int __lock;
} pthread_rwlock_t;

typedef struct {
  int __lock;
} pthread_spinlock_t;

typedef struct {
  int __lock;
} pthread_cond_t;

typedef struct {
  pthread_mutex_t __mutex;
} pthread_condattr_t;

typedef struct { int __attr; } pthread_mutexattr_t;
typedef struct { int __attr; } pthread_rwlockattr_t;
typedef struct { int __attr; } pthread_attr_t;

typedef int pthread_key_t;
typedef int pthread_once_t;

#define PTHREAD_MUTEX_INITIALIZER { { 0, 0, 0, 0, { 0, 0 } } }
#define PTHREAD_COND_INITIALIZER  { { 0, 0 } }
#define PTHREAD_RWLOCK_INITIALIZER { { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }
#define PTHREAD_ONCE_INIT 0

enum {
  PTHREAD_CREATE_JOINABLE = 0,
#define PTHREAD_CREATE_JOINABLE PTHREAD_CREATE_JOINABLE
  PTHREAD_CREATE_DETACHED = 1
#define PTHREAD_CREATE_DETACHED PTHREAD_CREATE_DETACHED
};

#define PTHREAD_CANCELED ((void *) -1)

__BEGIN_DECLS

extern int pthread_create(pthread_t *__restrict, const pthread_attr_t *__restrict,
                          void *(*)(void *), void *__restrict);
extern int pthread_join(pthread_t, void **);
extern int pthread_detach(pthread_t);
extern int pthread_cancel(pthread_t);
extern void pthread_exit(void *) __attribute__ ((__noreturn__));
extern int pthread_attr_init(pthread_attr_t *);
extern int pthread_attr_destroy(pthread_attr_t *);
extern int pthread_attr_setdetachstate(pthread_attr_t *, int);
extern int pthread_attr_getdetachstate(const pthread_attr_t *, int *);
extern int pthread_attr_setstacksize(pthread_attr_t *, size_t);
extern int pthread_attr_getstacksize(const pthread_attr_t *, size_t *);
extern int pthread_mutex_init(pthread_mutex_t *__restrict, const pthread_mutexattr_t *__restrict);
extern int pthread_mutex_destroy(pthread_mutex_t *);
extern int pthread_mutex_lock(pthread_mutex_t *);
extern int pthread_mutex_unlock(pthread_mutex_t *);
extern int pthread_mutex_trylock(pthread_mutex_t *);
extern int pthread_cond_init(pthread_cond_t *__restrict, const pthread_condattr_t *__restrict);
extern int pthread_cond_destroy(pthread_cond_t *);
extern int pthread_cond_signal(pthread_cond_t *);
extern int pthread_cond_broadcast(pthread_cond_t *);
extern int pthread_cond_wait(pthread_cond_t *__restrict, pthread_mutex_t *__restrict);
extern int pthread_cond_timedwait(pthread_cond_t *__restrict, pthread_mutex_t *__restrict,
                                  const struct timespec *__restrict);
extern int pthread_rwlock_init(pthread_rwlock_t *__restrict, const pthread_rwlockattr_t *__restrict);
extern int pthread_rwlock_destroy(pthread_rwlock_t *);
extern int pthread_rwlock_rdlock(pthread_rwlock_t *);
extern int pthread_rwlock_wrlock(pthread_rwlock_t *);
extern int pthread_rwlock_unlock(pthread_rwlock_t *);
extern int pthread_key_create(pthread_key_t *, void (*)(void *));
extern int pthread_key_delete(pthread_key_t);
extern void *pthread_getspecific(pthread_key_t);
extern int pthread_setspecific(pthread_key_t, const void *);
extern int pthread_once(pthread_once_t *, void (*)(void));
extern pthread_t pthread_self(void);
extern int pthread_equal(pthread_t, pthread_t);
extern int pthread_kill(pthread_t, int);
extern int pthread_sigmask(int, const sigset_t *__restrict, sigset_t *__restrict);
extern int pthread_setschedparam(pthread_t, int, const struct sched_param *);
extern int pthread_getschedparam(pthread_t, int *__restrict, struct sched_param *__restrict);
extern int pthread_setcancelstate(int, int *);
extern int pthread_setcanceltype(int, int *);
extern void pthread_testcancel(void);
extern void pthread_cleanup_push(void (*)(void *), void *);
extern void pthread_cleanup_pop(int);

__END_DECLS

#endif /* _PTHREAD_H */
