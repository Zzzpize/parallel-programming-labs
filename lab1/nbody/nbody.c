#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <pthread.h>
#include "timer.h"

#define DIM 3
#define X 0
#define Y 1
#define Z 2
#define G 6.67430e-11
#define DEFAULT_DT 0.01

typedef double vect_t[DIM];

struct particle_s {
   double m;
   vect_t s;
   vect_t v;
};

int thread_count;
int n;
long n_steps;
double delta_t = DEFAULT_DT;
struct particle_s* particles;
vect_t* forces;
vect_t* loc_forces;
FILE* out;

pthread_mutex_t barrier_mutex;
pthread_cond_t barrier_cond;
int barrier_count = 0;
unsigned barrier_cycle = 0;

void Usage(char* prog_name);
void Read_input(char* file_name);
void* Thread_work(void* rank);
void Barrier(void);
void Compute_force(int q, vect_t* my_forces);
void Update_part(int q);
void Write_header(FILE* f);
void Write_step(FILE* f, double t);

int main(int argc, char* argv[]) {
   double t_end, start, finish;
   if (argc != 4 && argc != 5) Usage(argv[0]);
   thread_count = strtol(argv[1], NULL, 10);
   t_end = strtod(argv[2], NULL);
   if (argc == 5) delta_t = strtod(argv[4], NULL);
   if (thread_count <= 0 || t_end <= 0 || delta_t <= 0) Usage(argv[0]);
   Read_input(argv[3]);
   n_steps = lround(t_end/delta_t);
   forces = malloc(n*sizeof(vect_t));
   loc_forces = malloc(thread_count*n*sizeof(vect_t));
#  ifndef NO_OUTPUT
   out = fopen("nbody.csv", "w");
   if (out == NULL) {
      perror("nbody.csv");
      exit(1);
   }
   Write_header(out);
   Write_step(out, 0.0);
#  endif
   pthread_mutex_init(&barrier_mutex, NULL);
   pthread_cond_init(&barrier_cond, NULL);
   pthread_t* thread_handles = malloc(thread_count*sizeof(pthread_t));
   GET_TIME(start);
   for (long i = 0; i < thread_count; i++) {
      int err = pthread_create(&thread_handles[i], NULL, Thread_work, (void*) i);
      if (err != 0) {
         fprintf(stderr, "pthread_create: %s\n", strerror(err));
         exit(1);
      }
   }
   for (int i = 0; i < thread_count; i++) pthread_join(thread_handles[i], NULL);
   GET_TIME(finish);
   printf("Elapsed time = %e seconds\n", finish - start);
#  ifndef NO_OUTPUT
   fclose(out);
#  endif
   pthread_cond_destroy(&barrier_cond);
   pthread_mutex_destroy(&barrier_mutex);
   free(thread_handles);
   free(loc_forces);
   free(forces);
   free(particles);
   return 0;
}

void Usage(char* prog_name) {
   fprintf(stderr, "usage: %s <nthreads> <t_end> <input_file> [delta_t]\n", prog_name);
   exit(1);
}

void Read_input(char* file_name) {
   FILE* f = fopen(file_name, "r");
   if (f == NULL) {
      perror(file_name);
      exit(1);
   }
   if (fscanf(f, "%d", &n) != 1 || n <= 0) {
      fprintf(stderr, "%s: bad number of particles\n", file_name);
      exit(1);
   }
   particles = malloc(n*sizeof(struct particle_s));
   for (int q = 0; q < n; q++) {
      struct particle_s* p = &particles[q];
      int count = fscanf(f, "%lf %lf %lf %lf %lf %lf %lf", &p->m, &p->s[X], &p->s[Y], &p->s[Z], &p->v[X], &p->v[Y], &p->v[Z]);
      if (count != 7 || p->m <= 0) {
         fprintf(stderr, "%s: bad particle %d\n", file_name, q + 1);
         exit(1);
      }
   }
   fclose(f);
}

void* Thread_work(void* rank) {
   long my_rank = (long) rank;
   int my_first = my_rank*n/thread_count;
   int my_last = (my_rank + 1)*n/thread_count;
   vect_t* my_forces = loc_forces + my_rank*n;

   for (long step = 1; step <= n_steps; step++) {
      memset(my_forces, 0, n*sizeof(vect_t));
      for (int q = my_rank; q < n; q += thread_count) Compute_force(q, my_forces);
      Barrier();
      for (int q = my_first; q < my_last; q++) {
         for (int d = 0; d < DIM; d++) forces[q][d] = 0.0;
         for (int t = 0; t < thread_count; t++)
            for (int d = 0; d < DIM; d++) forces[q][d] += loc_forces[t*n + q][d];
         Update_part(q);
      }
      Barrier();
#     ifndef NO_OUTPUT
      if (my_rank == 0) Write_step(out, step*delta_t);
#     endif
   }
   return NULL;
}

void Barrier(void) {
   pthread_mutex_lock(&barrier_mutex);
   unsigned my_cycle = barrier_cycle;
   barrier_count++;
   if (barrier_count == thread_count) {
      barrier_count = 0;
      barrier_cycle++;
      pthread_cond_broadcast(&barrier_cond);
   } else {
      while (my_cycle == barrier_cycle) pthread_cond_wait(&barrier_cond, &barrier_mutex);
   }
   pthread_mutex_unlock(&barrier_mutex);
}

void Compute_force(int q, vect_t* my_forces) {
   vect_t diff;

   for (int k = q + 1; k < n; k++) {
      for (int d = 0; d < DIM; d++) diff[d] = particles[k].s[d] - particles[q].s[d];
      double dist = sqrt(diff[X]*diff[X] + diff[Y]*diff[Y] + diff[Z]*diff[Z]);
      double c = G*particles[q].m*particles[k].m/(dist*dist*dist);
      for (int d = 0; d < DIM; d++) {
         my_forces[q][d] += c*diff[d];
         my_forces[k][d] -= c*diff[d];
      }
   }
}

void Update_part(int q) {
   double c = delta_t/particles[q].m;

   for (int d = 0; d < DIM; d++) {
      particles[q].s[d] += delta_t*particles[q].v[d];
      particles[q].v[d] += c*forces[q][d];
   }
}

void Write_header(FILE* f) {
   fprintf(f, "t");
   for (int q = 1; q <= n; q++) fprintf(f, ",x%d,y%d", q, q);
   fprintf(f, "\n");
}

void Write_step(FILE* f, double t) {
   fprintf(f, "%.8e", t);
   for (int q = 0; q < n; q++) fprintf(f, ",%.8e,%.8e", particles[q].s[X], particles[q].s[Y]);
   fprintf(f, "\n");
}
