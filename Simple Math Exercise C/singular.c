#include <stdio.h>
#include "singular.h"

void print(double a[], size_t size) {
    for (size_t i = 0; i < size; i++) {
        printf("%.2f ", a[i]);
    }
    printf("\n");
}

void shift(double a[], size_t size, double by) {
    for (size_t i = 0; i < size; i++) {
        a[i] += by;
    }
}

size_t filter(double a[], size_t count, enum filter_type t, double threshold) {
    size_t filteredCount = 0;
    for (size_t i = 0; i < count; i++) {
        double value = a[i];
        int conditionMet = 0;

        switch (t) {
            case EQ:
                conditionMet = (value == threshold);
                break;
            case NEQ:
                conditionMet = (value != threshold);
                break;
            case GEQ:
                conditionMet = (value >= threshold);
                break;
            case LEQ:
                conditionMet = (value <= threshold);
                break;
            case LESS:
                conditionMet = (value < threshold);
                break;
            case GREATER:
                conditionMet = (value > threshold);
                break;
            default:
                fprintf(stderr, "Invalid filter type\n");
                break;
        }

        if (conditionMet) {
            a[filteredCount++] = value;
        }
    }

    return filteredCount;
}
