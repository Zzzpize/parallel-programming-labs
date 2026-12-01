#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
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

int n;
struct particle_s* particles;
vect_t* forces;

void Usage(char* prog_name);
void Read_input(char* file_name);
void Compute_force(int q);
void Update_part(int q, double delta_t);
void Write_header(FILE* f);
void Write_step(FILE* f, double t);

int main(int argc, char* argv[]) {
   double t_end, delta_t = DEFAULT_DT, start, finish;
   if (argc != 3 && argc != 4) Usage(argv[0]);
   t_end = strtod(argv[1], NULL);
   if (argc == 4) delta_t = strtod(argv[3], NULL);
   if (t_end <= 0 || delta_t <= 0) Usage(argv[0]);
   Read_input(argv[2]);
   forces = malloc(n*sizeof(vect_t));
   FILE* out = fopen("nbody.csv", "w");
   if (out == NULL) {
      perror("nbody.csv");
      exit(1);
   }
   long n_steps = lround(t_end/delta_t);
   Write_header(out);
   Write_step(out, 0.0);
   GET_TIME(start);
   for (long step = 1; step <= n_steps; step++) {
      memset(forces, 0, n*sizeof(vect_t));
      for (int q = 0; q < n; q++) Compute_force(q);
      for (int q = 0; q < n; q++) Update_part(q, delta_t);
      Write_step(out, step*delta_t);
   }
   GET_TIME(finish);
   printf("Elapsed time = %e seconds\n", finish - start);
   fclose(out);
   free(forces);
   free(particles);
   return 0;
}

void Usage(char* prog_name) {
   fprintf(stderr, "usage: %s <t_end> <input_file> [delta_t]\n", prog_name);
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

void Compute_force(int q) {
   vect_t diff;

   for (int k = q + 1; k < n; k++) {
      for (int d = 0; d < DIM; d++) diff[d] = particles[k].s[d] - particles[q].s[d];
      double dist = sqrt(diff[X]*diff[X] + diff[Y]*diff[Y] + diff[Z]*diff[Z]);
      double c = G*particles[q].m*particles[k].m/(dist*dist*dist);
      for (int d = 0; d < DIM; d++) {
         forces[q][d] += c*diff[d];
         forces[k][d] -= c*diff[d];
      }
   }
}

void Update_part(int q, double delta_t) {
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
