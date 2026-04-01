#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Linear Search
int linear_search(int *arr, int n, int key, double *timp) {
    clock_t start = clock();

    for (int i = 0; i < n; i++) {
        if (arr[i] == key) {
            clock_t end = clock();
            *timp = (double)(end - start) / CLOCKS_PER_SEC;
            return i;
        }
    }

    clock_t end = clock();
    *timp = (double)(end - start) / CLOCKS_PER_SEC;
    return -1;
}

// Quick Sort pentru sortare (necesar pentru binary search)
int partition(int *arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return i + 1;
}

void quick_sort_rec(int *arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort_rec(arr, low, pi - 1);
        quick_sort_rec(arr, pi + 1, high);
    }
}

void quick_sort(int *arr, int n) {
    quick_sort_rec(arr, 0, n - 1);
}

// Binary Search
int binary_search(int *arr, int n, int key, double *timp) {
    clock_t start = clock();

    int left = 0;
    int right = n - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] == key) {
            clock_t end = clock();
            *timp = (double)(end - start) / CLOCKS_PER_SEC;
            return mid;
        }

        if (arr[mid] < key) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    clock_t end = clock();
    *timp = (double)(end - start) / CLOCKS_PER_SEC;
    return -1;
}

// Functie pentru generare numere aleatoare
void generare_tablou(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 20000;
    }
}

int main() {
    // Dimensiunile pentru test
    int dimensiuni[] = {100, 1000, 10000, 100000};
    int numar_teste = 4;
    int numar_cautari = 10000;  // 10000 de cautari

    FILE *fisier = fopen("analiza_cautari.txt", "w");
    if (fisier == NULL) {
        printf("Eroare la deschiderea fisierului!\n");
        return 1;
    }

    printf("\n");
    printf("============================================================\n");
    printf("     ANALIZA EMPIRICA - SARCINA 2.2\n");
    printf("     Se efectueaza %d cautari pentru fiecare dimensiune\n", numar_cautari);
    printf("============================================================\n\n");

    // Scriem antetul tabelului in fisier
    fprintf(fisier, "============================================================\n");
    fprintf(fisier, "     ANALIZA EMPIRICA - SARCINA 2.2\n");
    fprintf(fisier, "     %d cautari pentru fiecare dimensiune\n", numar_cautari);
    fprintf(fisier, "============================================================\n");
    fprintf(fisier, "Data: %s\n", __DATE__);
    fprintf(fisier, "============================================================\n\n");

    fprintf(fisier, "+---------------------+------------+------------+------------+------------+\n");
    fprintf(fisier, "| %-19s | %-10s | %-10s | %-10s | %-10s |\n",
            "N", "100", "1000", "10000", "100000");
    fprintf(fisier, "+---------------------+------------+------------+------------+------------+\n");

    srand(time(NULL));

    // Testam Linear Search
    printf("Testare Linear Search pentru %d cautari...\n", numar_cautari);
    fprintf(fisier, "| %-19s |", "Linear search");

    for (int i = 0; i < numar_teste; i++) {
        int n = dimensiuni[i];
        printf("  N = %d... ", n);
        fflush(stdout);

        // Generam tabloul
        int *tablou = (int*)malloc(n * sizeof(int));
        generare_tablou(tablou, n);

        // Generam numerele de cautat (10000 de numere)
        int *numere_cautate = (int*)malloc(numar_cautari * sizeof(int));
        for (int j = 0; j < numar_cautari; j++) {
            numere_cautate[j] = rand() % 20000;
        }

        // Masuram timpul TOTAL pentru toate cautarile
        double timp_total = 0.0;

        for (int j = 0; j < numar_cautari; j++) {
            double timp_cautare;
            linear_search(tablou, n, numere_cautate[j], &timp_cautare);
            timp_total += timp_cautare;
        }

        printf("timp total = %.6f sec\n", timp_total);
        fprintf(fisier, " %-10.6f |", timp_total);

        free(tablou);
        free(numere_cautate);
    }
    fprintf(fisier, "\n");

    // Testam Binary Search
    printf("\nTestare Binary Search pentru %d cautari...\n", numar_cautari);
    fprintf(fisier, "| %-19s |", "Binary search");

    for (int i = 0; i < numar_teste; i++) {
        int n = dimensiuni[i];
        printf("  N = %d... ", n);
        fflush(stdout);

        // Generam tabloul
        int *tablou = (int*)malloc(n * sizeof(int));
        generare_tablou(tablou, n);

        // Sortam tabloul pentru binary search
        quick_sort(tablou, n);

        // Generam numerele de cautat (10000 de numere)
        int *numere_cautate = (int*)malloc(numar_cautari * sizeof(int));
        for (int j = 0; j < numar_cautari; j++) {
            numere_cautate[j] = rand() % 20000;
        }

        // Masuram timpul TOTAL pentru toate cautarile
        double timp_total = 0.0;

        for (int j = 0; j < numar_cautari; j++) {
            double timp_cautare;
            binary_search(tablou, n, numere_cautate[j], &timp_cautare);
            timp_total += timp_cautare;
        }

        printf("timp total = %.6f sec\n", timp_total);
        fprintf(fisier, " %-10.6f |", timp_total);

        free(tablou);
        free(numere_cautate);
    }
    fprintf(fisier, "\n");

    fprintf(fisier, "+---------------------+------------+------------+------------+------------+\n");
    fprintf(fisier, "\n");

    // Adaugam note explicative
    fprintf(fisier, "============================================================\n");
    fprintf(fisier, "NOTE:\n");
    fprintf(fisier, "- Timpurile afisate sunt timpii TOTALI pentru %d cautari\n", numar_cautari);
    fprintf(fisier, "- Tablourile sunt generate aleator cu valori intre 0 si 19999\n");
    fprintf(fisier, "- Binary Search necesita tablou sortat (timpul de sortare NU este inclus)\n");
    fprintf(fisier, "============================================================\n");

    fclose(fisier);

    printf("\n============================================================\n");
    printf("     ANALIZA COMPLETATA!\n");
    printf("============================================================\n");
    printf("S-au efectuat %d cautari pentru fiecare dimensiune.\n", numar_cautari);
    printf("Rezultatele au fost salvate in fisierul:\n");
    printf("analiza_cautari.txt\n");
    printf("============================================================\n");

    return 0;
}
