#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CYLINDERS 200
#define REQUESTS 10000

static int cmp_int(const void *a, const void *b)
{
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

static void run_load(const char *label, int range, unsigned int seed)
{
    int *r = malloc(REQUESTS * sizeof *r);
    if (!r) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    srand(seed);
    for (int i = 0; i < REQUESTS; i++) r[i] = rand() % range;

    /* FCFS is used here as a reproducible baseline. */
    long long movement = 0;
    int head = 53;
    for (int i = 0; i < REQUESTS; i++) {
        movement += abs(r[i] - head);
        head = r[i];
    }

    /* Approximate queue waiting rank in FCFS: arrival-order position.
       This is a workload simulation, not a real device latency measurement. */
    qsort(r, REQUESTS, sizeof *r, cmp_int);
    printf("%s: requests=%d, cylinder_range=%d, FCFS total movement=%lld, "
           "mean movement/request=%.3f, max queue rank=%d\n",
           label, REQUESTS, range, movement,
           (double)movement / REQUESTS, REQUESTS - 1);
    free(r);
}

int main(void)
{
    run_load("Light", 40, 101u);
    run_load("Medium", 120, 202u);
    run_load("Heavy", CYLINDERS, 303u);
    puts("Note: max queue rank is not elapsed waiting time; use a timed arrival/service model for latency.");
    return 0;
}
