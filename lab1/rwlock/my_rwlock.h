#ifndef _MY_RWLOCK_H_
#define _MY_RWLOCK_H_

#include <pthread.h>

typedef struct {
   pthread_mutex_t mutex;
   pthread_cond_t rd_cond;
   pthread_cond_t wr_cond;
   int readers;
   int rd_waiting;
   int wr_waiting;
   int writer;
} my_rwlock_t;

void my_rwlock_init(my_rwlock_t* rw);
void my_rwlock_destroy(my_rwlock_t* rw);
void my_rwlock_rdlock(my_rwlock_t* rw);
void my_rwlock_wrlock(my_rwlock_t* rw);
void my_rwlock_unlock(my_rwlock_t* rw);

#endif
