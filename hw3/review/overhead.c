/* Сокращенная версия микробенчмарка overhead.c из семинара C4:
   измерение стоимости fork/join (parallel). */
#include <omp.h>
#include <stdio.h>
int main(void)
{
    const int reps = 20000;
    volatile int sink = 0;
    #pragma omp parallel
    { if (omp_get_thread_num() < 0) sink = 1; }
    double t0 = omp_get_wtime();
    for (int i=0; i<reps; i++) {
        #pragma omp parallel
        { if (omp_get_thread_num() < 0) sink = 1; }
    }
    printf("parallel %.3f\n", (omp_get_wtime()-t0)*1e6/reps);
    return sink;
}
