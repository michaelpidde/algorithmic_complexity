// gcc constant_complexity2.c -o cc2 && cc2

#include "stdio.h"
#include "stdlib.h"
#include "timer.h"

int get_at_index(void* a, int i, size_t s) {
    return *(int*)(a + (i * s));
}

int main() {
    timer start, end;

    int* items = malloc(sizeof(int) * 10000);
    items[0] = 100;
    items[5000] = 2000;
    items[2] = 30000;

    get_time(&start);

    // Timed logic
    int value = get_at_index(items, 5000, sizeof(int));

    get_time(&end);

    printf("Second item: %d\n", value);
    print_time(start, end);
}