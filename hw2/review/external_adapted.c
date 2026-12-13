/*
 * Внешняя реализация CIC: dep_private одногруппника LukashinAA.
 * Источник: https://github.com/LukashinAA/openmp-course
 * Коммит: 309d1774aee5e9704413af340455a288a710d27a
 * Файл: hw2/src/cic.c
 *
 * Для сравнения функция переименована в dep_custom.
 * Удалены только встроенные замеры времени.
 */
static int dep_custom(const problem_t *P, double *rho)
{
    size_t ng = P->ng;
    int capacity = omp_get_max_threads();
    if (ng > SIZE_MAX / sizeof(double) / (size_t)capacity) return 1;
    double *grids = malloc((size_t)capacity * ng * sizeof *grids);
    if (!grids) return 1;
    #pragma omp parallel default(none) shared(P, rho, ng, grids)
    {
        double *local = grids + (size_t)omp_get_thread_num() * ng;
        int threads = omp_get_num_threads();
        memset(local, 0, ng * sizeof *local);
        #pragma omp for
        for (long p = 0; p < P->np; p++) deposit_one(P, p, local);
        #pragma omp for
        for (size_t g = 0; g < ng; g++) {
            double sum = 0.0;
            for (int t = 0; t < threads; t++) sum += grids[(size_t)t * ng + g];
            rho[g] += sum;
        }
    }
    free(grids);
    return 0;
}

