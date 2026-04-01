#ifndef SORTARE_H
#define SORTARE_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

typedef struct {
    int *tablou;
    int dimensiune;
    FILE *fisier_log;
} Tablou;

// Functii de baza
void init_fisier(Tablou *t);
void close_fisier(Tablou *t);
void scrie_in_fisier(Tablou *t, const char *text);
void scrie_timp(Tablou *t, const char *metoda, double timp);

// Functii meniu
void init_random(Tablou *t);
void afisare(Tablou *t);
void eliberare_memorie(Tablou *t);
void sortare_simple(Tablou *t);
void sortare_avansata(Tablou *t);

// Algoritmi de sortare
void bubble_sort(int *arr, int n, double *timp);
void selection_sort(int *arr, int n, double *timp);
void insertion_sort(int *arr, int n, double *timp);
void merge_sort(int *arr, int n, double *timp);
void quick_sort(int *arr, int n, double *timp);
void heap_sort(int *arr, int n, double *timp);

#endif
