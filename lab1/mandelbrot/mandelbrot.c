#include <stdio.h>
#include <stdlib.h>
#include "my_rand.h"
#include "timer.h"

#define MAX_ITER 1000
#define X_MIN (-2.0)
#define X_MAX 0.5
#define Y_MIN (-1.25)
#define Y_MAX 1.25

long npoints;
double* points;

void Usage(char* prog_name);
int In_set(double cx, double cy);
void Find_points(void);
void Write_csv(char* file_name);

int main(int argc, char* argv[]) {
   double start, finish;
   if (argc != 2) Usage(argv[0]);
   npoints = strtol(argv[1], NULL, 10);
   if (npoints <= 0) Usage(argv[0]);
   points = malloc(2*npoints*sizeof(double));
   GET_TIME(start);
   Find_points();
   GET_TIME(finish);
   printf("Elapsed time = %e seconds\n", finish - start);
   Write_csv("mandelbrot.csv");
   free(points);
   return 0;
}

void Usage(char* prog_name) {
   fprintf(stderr, "usage: %s <npoints>\n", prog_name);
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

void Find_points(void) {
   unsigned seed = 1;
   long i = 0;

   while (i < npoints) {
      double cx = X_MIN + (X_MAX - X_MIN)*my_drand(&seed);
      double cy = Y_MIN + (Y_MAX - Y_MIN)*my_drand(&seed);
      if (In_set(cx, cy)) {
         points[2*i] = cx;
         points[2*i + 1] = cy;
         i++;
      }
   }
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
