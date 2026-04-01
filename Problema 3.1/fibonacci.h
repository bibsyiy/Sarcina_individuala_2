#ifndef FIBONACCI_H
#define FIBONACCI_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structura pentru numere mari
typedef struct {
    char *digits;     // Cifrele numarului (stocate invers: digits[0] = unitati)
    int length;       // Numarul de cifre
} BigNumber;

// Functii pentru numere mari
BigNumber* create_bignumber(int capacity);
void free_bignumber(BigNumber *num);
void bignumber_add(BigNumber *result, BigNumber *a, BigNumber *b);
void bignumber_copy(BigNumber *dest, BigNumber *src);
char* bignumber_to_string(BigNumber *num);

// Functia principala Fibonacci
BigNumber* fibonacci(int n, double *timp);

// Functie pentru salvare in fisier
void save_to_file(int n, char *result, double timp);

#endif
