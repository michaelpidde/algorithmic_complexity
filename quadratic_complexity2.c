#include "stdio.h"
#include "stdlib.h"
#include "stdint.h"
#include "inttypes.h"
#include "time.h"
#include "timer.h"

typedef struct {
    int hasDuplicate;
    double time;
    uint64_t iterations;
} Result;

// time(0) is often used in srand(), however time(0) has a 1 second resolution, so multipe rand calls within 1
// second can result in a duplicate. QueryPerformanceCounter is high-resolution.
void seed_rand() {
    unsigned seed;
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    srand((unsigned)counter.QuadPart);
}

void init(int* a, size_t s) {
    for(int i = 0; i < s; ++i) {
        a[i] = rand() % s;
    }
}

int has_duplicate(int* a, size_t s, Result* r) {
    uint64_t iterations = 0;

    int ret = 0;
    for(int i = 0; i < s; ++i) {
        for(int j = i + 1; j < s; ++j) {
            ++iterations;
            if(a[i] == a[j]) {
                ret = 1;
                break;
            }
        }
    }

    r->iterations = iterations;
    return ret;
}

int main() {
    timer start, end;

    seed_rand();

    const size_t size = 100000;
    int* items = malloc(sizeof(int) * size);

    const int iterations = 1000;
    Result* results = malloc(sizeof(Result) * iterations);

    printf("HasDupe,Iterations,Time\n");
    for(int i = 0; i < iterations; ++i) {
        // Reinit each iteration
        init(items, size);

        get_time(&start);
        results[i].hasDuplicate = has_duplicate(items, size, &results[i]);
        get_time(&end);
        results[i].time = get_elapsed(start, end);

        printf("%d,%" PRIu64 ",%.7f\n",
            results[i].hasDuplicate, results[i].iterations, results[i].time);
    }
}