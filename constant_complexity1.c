// gcc constant_complexity1.c -o cc1 && cc1

#include "stdio.h"
#include "stdlib.h"
#include "timer.h"

int get_at_index(int* a, int i) {
    return *(a + i);
}

int main() {
    timer start, end;

    int* items = malloc(sizeof(int) * 5);
    items[0] = 100;
    items[1] = 2000;
    items[2] = 30000;

    get_time(&start);

    // Timed logic
    int value = get_at_index(items, 1);

    get_time(&end);

    printf("Second item: %d\n", value);
    print_time(start, end);
}