// gcc quadratic_complexity.c -o qc1 && qc1 > qc1.csv

#include "stdio.h"
#include "stdlib.h"
#include "stdint.h"
#include "inttypes.h"
#include "timer.h"

int has_duplicate(int* a, size_t s) {
    uint64_t iterations = 0;

    for(int i = 0; i < s; ++i) {
        for(int j = i + 1; j < s; ++j) {
            ++iterations;
            if(a[i] == a[j]) {
                return 1;
            }
        }
    }

    printf("Iterations: %" PRIu64 "\n", iterations);
    return 0;
}

int main() {
    timer start, end;

    const size_t size = 100000;
    int* items = malloc(sizeof(int) * size);

    for(int i = 0; i < size; ++i) {
        items[i] = i;
    }

    get_time(&start);
    int duplicate = has_duplicate(items, size);
    get_time(&end);
    print_time(start, end);
}