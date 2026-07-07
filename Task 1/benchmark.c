#include <stdio.h>
#include <time.h>
#include "blis.h"
#include <bits/time.h>

double get_time_sec()
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);

    return ts.tv_sec + ts.tv_nsec / 1e9;
}

int main()
{
    bli_init();

    FILE *fp = fopen("results.csv", "w");

    if (!fp)
    {
        printf("Failed to create CSV file\n");
        return 1;
    }

    int sizes[] =
    {
        2048,
        4096,
        6144,
        8192
        // 10240,
        // 12288,
        // 14336,
        // 16384
    };

    const int NUM_SIZES = 4;
    const int NUM_RUNS  = 100;

    // CSV header
    fprintf(fp,
        "Run,2048,4096,6144,8192,10240,12288,14336,16384\n");

    for (int run = 39; run < NUM_RUNS; run++)
    {
        fprintf(fp, "%d", run + 1);

        printf("Run %d/%d\n", run + 1, NUM_RUNS);

        for (int s = 0; s < NUM_SIZES; s++)
        {
            int N = sizes[s];

            obj_t A, B, C;

            bli_obj_create(BLIS_DOUBLE, N, N, 0, 0, &A);
            bli_obj_create(BLIS_DOUBLE, N, N, 0, 0, &B);
            bli_obj_create(BLIS_DOUBLE, N, N, 0, 0, &C);

            bli_randm(&A);
            bli_randm(&B);
            bli_setm(&BLIS_ZERO, &C);

            double start = get_time_sec();

            bli_gemm(
                &BLIS_ONE,
                &A,
                &B,
                &BLIS_ZERO,
                &C
            );

            double end = get_time_sec();

            double elapsed = end - start;

            fprintf(fp, ",%.6f", elapsed);

            printf(
                "  N=%d  Time=%.6f sec\n",
                N,
                elapsed
            );

            bli_obj_free(&A);
            bli_obj_free(&B);
            bli_obj_free(&C);
        }

        fprintf(fp, "\n");
        fflush(fp);
    }

    fclose(fp);

    bli_finalize();

    printf("\nResults saved to results.csv\n");

    return 0;
}