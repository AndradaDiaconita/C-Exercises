#include <stdio.h>
#include <string.h>
#include "aggregate.h"

static double _count(double* arr, int size) {
    return (double)size;
}

static double _min(double* arr, int size) {
    double min = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
    }
    return min;
}

static double _max(double* arr, int size) {
    double max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

static double _sum(double* arr, int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

static double _avg(double* arr, int size) {
    double sum = _sum(arr, size);
    return sum / size;
}

static double _pavg(double* arr, int size) {
    double min = _min(arr, size);
    double max = _max(arr, size);
    return (min + max) / 2.0;
}

double aggregate(const char* func, double* arr, int size) {
    AggregateFunction functions[] = {
        &_count,
        &_min,
        &_max,
        &_sum,
        &_avg,
        &_pavg
    };
    const char* functionNames[] = {
        "count",
        "min",
        "max",
        "sum",
        "avg",
        "pavg"
    };
    int numFunctions = sizeof(functions) / sizeof(AggregateFunction);

    // Convert the function name to lowercase
    char lowerFunc[10];
    int i;
    for (i = 0; func[i]; i++) {
        lowerFunc[i] = tolower(func[i]);
    }
    lowerFunc[i] = '\0';

    // Find the matching function
    for (i = 0; i < numFunctions; i++) {
        if (strcmp(lowerFunc, functionNames[i]) == 0) {
            return functions[i](arr, size);
        }
    }

    // Function not found, print error
    fprintf(stderr, "Invalid function name: %s\n", func);
    return 0.0;
}
