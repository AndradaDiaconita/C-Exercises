#ifndef SINGULAR_H
#define SINGULAR_H

enum filter_type { EQ = 0, NEQ, GEQ, LEQ, LESS, GREATER };

void print(double a[], size_t size);
void shift(double a[], size_t size, double by);
size_t filter(double a[], size_t count, enum filter_type t, double threshold);

#endif  // SINGULAR_H
