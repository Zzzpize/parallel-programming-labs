#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "my_rand.h"
#include "my_rwlock.h"

int thread_count;
long ops;
my_rwlock_t rw;
long a = 0, b = 0;

pthread_mutex_t count_mutex;
int n_rd = 0, n_wr = 0, max_rd = 0;
long errors = 0, writes = 0;

void Usage(char* prog_name);
void* Thread_work(void* rank);
void Enter(int wr);
void Leave(int wr);

int main(int argc, char* argv[]) {
   if (argc != 3) Usage(argv[0]);
   thread_count = strtol(argv[1], NULL, 10);
   ops = strtol(argv[2], NULL, 10);
   if (thread_count <= 0 || ops <= 0) Usage(argv[0]);
   my_rwlock_init(&rw);
   pthread_mutex_init(&count_mutex, NULL);
   pthread_t* thread_handles = malloc(thread_count*sizeof(pthread_t));
   for (long i = 0; i < thread_count; i++) pthread_create(&thread_handles[i], NULL, Thread_work, (void*) i);
   for (int i = 0; i < thread_count; i++) pthread_join(thread_handles[i], NULL);
   if (a != writes || b != writes) errors++;
   printf("writes = %ld, a = %ld, b = %ld\n", writes, a, b);
   printf("max readers = %d\n", max_rd);
   printf("errors = %ld\n", errors);
   free(thread_handles);
   pthread_mutex_destroy(&count_mutex);
   my_rwlock_destroy(&rw);
   return errors != 0;
}

void Usage(char* prog_name) {
   fprintf(stderr, "usage: %s <nthreads> <ops_per_thread>\n", prog_name);
   exit(1);
}

void* Thread_work(void* rank) {
   long my_rank = (long) rank;
   unsigned seed = my_rank + 1;
   long my_errors = 0, my_writes = 0;

   for (long i = 0; i < ops; i++) {
      if (my_drand(&seed) < 0.8) {
         my_rwlock_rdlock(&rw);
         Enter(0);
         for (int j = 0; j < 100; j++)
            if (a != b) my_errors++;
         Leave(0);
         my_rwlock_unlock(&rw);
      } else {
         my_rwlock_wrlock(&rw);
         Enter(1);
         a++;
         for (int j = 0; j < 100; j++)
            if (a == b) my_errors++;
         b++;
         my_writes++;
         Leave(1);
         my_rwlock_unlock(&rw);
      }
   }
   pthread_mutex_lock(&count_mutex);
   errors += my_errors;
   writes += my_writes;
   pthread_mutex_unlock(&count_mutex);
   return NULL;
}

void Enter(int wr) {
   pthread_mutex_lock(&count_mutex);
   if (n_wr > 0 || (wr && n_rd > 0)) errors++;
   if (wr) {
      n_wr++;
   } else {
      n_rd++;
      if (n_rd > max_rd) max_rd = n_rd;
   }
   pthread_mutex_unlock(&count_mutex);
}

void Leave(int wr) {
   pthread_mutex_lock(&count_mutex);
   if (wr) n_wr--;
   else n_rd--;
   pthread_mutex_unlock(&count_mutex);
}
