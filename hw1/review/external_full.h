/* Функция из review/external.c для аудита. */
static double forces_full_external(int n, int lj, const double *x, const double *y,
                          const double *z, const double *q,
                          double *fx, double *fy, double *fz)
{
    double e = 0.0;

    #pragma omp parallel for default(none) \
        shared(n, lj, x, y, z, q, fx, fy, fz) \
        reduction(+:e) schedule(runtime)
    for (int i = 0; i < n; i++) {
        double sx = 0.0;
        double sy = 0.0;
        double sz = 0.0;

        for (int j = 0; j < n; j++) {
            if (i == j)
                continue;

            double dx = x[i] - x[j];
            double dy = y[i] - y[j];
            double dz = z[i] - z[j];
            double c;

            e += pair(lj, q[i], q[j],
                      dx * dx + dy * dy + dz * dz, &c);

            sx += c * dx;
            sy += c * dy;
            sz += c * dz;
        }

        fx[i] = sx;
        fy[i] = sy;
        fz[i] = sz;
    }

    return e / 2.0;
}
