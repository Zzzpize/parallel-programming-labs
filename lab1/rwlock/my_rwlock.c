#include "my_rwlock.h"

void my_rwlock_init(my_rwlock_t* rw) {
   pthread_mutex_init(&rw->mutex, NULL);
   pthread_cond_init(&rw->rd_cond, NULL);
   pthread_cond_init(&rw->wr_cond, NULL);
   rw->readers = 0;
   rw->rd_waiting = 0;
   rw->wr_waiting = 0;
   rw->writer = 0;
}

void my_rwlock_destroy(my_rwlock_t* rw) {
   pthread_cond_destroy(&rw->wr_cond);
   pthread_cond_destroy(&rw->rd_cond);
   pthread_mutex_destroy(&rw->mutex);
}

void my_rwlock_rdlock(my_rwlock_t* rw) {
   pthread_mutex_lock(&rw->mutex);
   rw->rd_waiting++;
   while (rw->writer || rw->wr_waiting > 0) pthread_cond_wait(&rw->rd_cond, &rw->mutex);
   rw->rd_waiting--;
   rw->readers++;
   pthread_mutex_unlock(&rw->mutex);
}

void my_rwlock_wrlock(my_rwlock_t* rw) {
   pthread_mutex_lock(&rw->mutex);
   rw->wr_waiting++;
   while (rw->writer || rw->readers > 0) pthread_cond_wait(&rw->wr_cond, &rw->mutex);
   rw->wr_waiting--;
   rw->writer = 1;
   pthread_mutex_unlock(&rw->mutex);
}

void my_rwlock_unlock(my_rwlock_t* rw) {
   pthread_mutex_lock(&rw->mutex);
   if (rw->writer) rw->writer = 0;
   else rw->readers--;
   if (rw->wr_waiting > 0) {
      if (rw->readers == 0) pthread_cond_signal(&rw->wr_cond);
   } else if (rw->rd_waiting > 0) {
      pthread_cond_broadcast(&rw->rd_cond);
   }
   pthread_mutex_unlock(&rw->mutex);
}
