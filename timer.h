#pragma once

#define WIN32_LEAN_AND_MEAN
#include "windows.h"

typedef LARGE_INTEGER timer;

void get_time(timer* t) {
    QueryPerformanceCounter(t);
}

double get_elapsed(timer start, timer end) {
    LARGE_INTEGER freq;
    QueryPerformanceFrequency(&freq);
    return (double)(end.QuadPart - start.QuadPart) / freq.QuadPart;
}

void print_time(timer start, timer end) {
    printf("Time: %.7f seconds\n", get_elapsed(start, end));
}