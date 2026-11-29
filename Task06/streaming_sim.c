#include <stdio.h>
#include <stdlib.h>

#define N 10000

int main(void)
{
    unsigned int seed = 42u;
    double hdd_total_ms = 0.0, ssd_total_ms = 0.0;
    for (int i = 0; i < N; i++) {
        seed = 1664525u * seed + 1013904223u;
        double random_fraction = (double)(seed % 10000u) / 10000.0;
        /* Synthetic per-request service-time assumptions, not measured values. */
        double hdd_ms = 8.0 + random_fraction * 12.0;
        double ssd_ms = 0.10 + random_fraction * 0.40;
        hdd_total_ms += hdd_ms;
        ssd_total_ms += ssd_ms;
    }
    printf("Synthetic requests: %d\n", N);
    printf("HDD-model mean service time: %.3f ms\n", hdd_total_ms / N);
    printf("SSD-model mean service time: %.3f ms\n", ssd_total_ms / N);
    puts("These are model outputs from stated assumptions, not measurements of physical drives.");
    return 0;
}
