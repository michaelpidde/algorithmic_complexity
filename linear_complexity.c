// gcc linear_complexity.c -o lc1 && lc1

#include "stdio.h"
#include "stdlib.h"
#include "stdint.h"
#include "timer.h"

void init(int* a, size_t s) {
    int max = 5;
    int accumulator = 1;
    for(int i = 0; i < s; ++i) {
        if(accumulator > max) {
            accumulator = 1;
        }
        a[i] = accumulator++;
    }
}

// Disable gcc optimization and prevent loop unrolling just for this function.
__attribute__((noinline, optimize("O0")))
int64_t sum(int* a, size_t s) {
    int sum = 0;
    for(int i = 0; i < s; ++i) {
        sum += a[i];
    }
    return sum;
}

int main() {
    timer start, end;

    size_t size = 50000;
    int* items = malloc(sizeof(int) * size);
    init(items, size);

    get_time(&start);

    // Timed logic
    int64_t total = sum(items, size);

    get_time(&end);

    printf("Sum: %d\n", total);
    print_time(start, end);
}