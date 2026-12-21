/*
 * Адаптация solve_C из материалов семинара С4:
 * seminars/s04-proizvoditelnost/code/heat2d.c.
 * Исходная идея: один регион, приватные указатели, обход по столбцам.
 * Адаптированы структура grid_t, индексы AT, границы D/M.
 * Этот файл включается в heat.c, поэтому использует его типы и макросы.
 */
static double *solve_C(const grid_t *g, int steps, double *u0, double *un0)
{
    #pragma omp parallel
    {
        double *u = u0, *un = un0;
        for (int s = 0; s < steps; s++) {
            if (g->bc == 'M') {
                int n = g->n;
                #pragma omp for schedule(static)
                for (int k = 0; k <= n; k++) {
                    AT(g, u, n + 1, k) = AT(g, u, n - 1, k);
                    AT(g, u, k, n + 1) = AT(g, u, k, n - 1);
                }
            }
            #pragma omp for schedule(static)
            for (int j = 1; j <= g->last; j++)
                for (int i = 1; i <= g->last; i++)
                    AT(g, un, i, j) = AT(g, u, i, j) + g->r *
                        (AT(g, u, i - 1, j) + AT(g, u, i + 1, j)
                        + AT(g, u, i, j - 1) + AT(g, u, i, j + 1)
                        - 4.0 * AT(g, u, i, j));
            double *t = u; u = un; un = t;
        }
    }
    return steps % 2 ? un0 : u0;
}
