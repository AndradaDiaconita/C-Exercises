#ifndef AGGREGATE_H
#define AGGREGATE_H

typedef double (*AggregateFunction)(double*, int);

double aggregate(const char* func, double* arr, int size);

#endif  // AGGREGATE_H
