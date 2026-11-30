#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "my_rand.h"
#include "timer.h"

#define MAX_ITER 1000
#define X_MIN (-2.0)
#define X_MAX 0.5
#define Y_MIN (-1.25)
#define Y_MAX 1.25

int thread_count;
long npoints;
double* points;

void Usage(char* prog_name);
int In_set(double cx, double cy);
void* Find_points(void* rank);
void Write_csv(char* file_name);

int main(int argc, char* argv[]) {
   double start, finish;
   if (argc != 3) Usage(argv[0]);
   thread_count = strtol(argv[1], NULL, 10);
   npoints = strtol(argv[2], NULL, 10);
   if (thread_count <= 0 || npoints <= 0) Usage(argv[0]);
   points = malloc(2*npoints*sizeof(double));
   pthread_t* thread_handles = malloc(thread_count*sizeof(pthread_t));
   GET_TIME(start);
   for (long i = 0; i < thread_count; i++) {
      int err = pthread_create(&thread_handles[i], NULL, Find_points, (void*) i);
      if (err != 0) {
         fprintf(stderr, "pthread_create: %s\n", strerror(err));
         exit(1);
      }
   }
   for (int i = 0; i < thread_count; i++) pthread_join(thread_handles[i], NULL);
   GET_TIME(finish);
   printf("Elapsed time = %e seconds\n", finish - start);
   Write_csv("mandelbrot.csv");
   free(thread_handles);
   free(points);
   return 0;
}

void Usage(char* prog_name) {
   fprintf(stderr, "usage: %s <nthreads> <npoints>\n", prog_name);
   exit(1);
}

int In_set(double cx, double cy) {
   double x = 0.0, y = 0.0;

   for (int k = 0; k < MAX_ITER; k++) {
      double x_new = x*x - y*y + cx;
      y = 2.0*x*y + cy;
      x = x_new;
      if (x*x + y*y >= 4.0) return 0;
   }
   return 1;
}

void* Find_points(void* rank) {
   long my_rank = (long) rank;
   long my_first = my_rank*npoints/thread_count;
   long my_last = (my_rank + 1)*npoints/thread_count;
   unsigned seed = my_rank + 1;
   long i = my_first;

   while (i < my_last) {
      double cx = X_MIN + (X_MAX - X_MIN)*my_drand(&seed);
      double cy = Y_MIN + (Y_MAX - Y_MIN)*my_drand(&seed);
      if (In_set(cx, cy)) {
         points[2*i] = cx;
         points[2*i + 1] = cy;
         i++;
      }
   }
   return NULL;
}

void Write_csv(char* file_name) {
   FILE* f = fopen(file_name, "w");
   if (f == NULL) {
      perror(file_name);
      exit(1);
   }
   fprintf(f, "x,y\n");
   for (long i = 0; i < npoints; i++) fprintf(f, "%.8f,%.8f\n", points[2*i], points[2*i + 1]);
   fclose(f);
}
