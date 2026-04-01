#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Insertion Sort (metoda simpla)
void insertion_sort(int *arr, int n, double *timp) {
    clock_t start = clock();

    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }

    clock_t end = clock();
    *timp = (double)(end - start) / CLOCKS_PER_SEC;
}

// Quick Sort (metoda avansata)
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

void quick_sort(int *arr, int n, double *timp) {
    clock_t start = clock();
    quick_sort_rec(arr, 0, n - 1);
    clock_t end = clock();
    *timp = (double)(end - start) / CLOCKS_PER_SEC;
}

// Functie pentru generare numere aleatoare
void generare_tablou(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000;
    }
}

// Functie pentru copiere tablou
void copiere_tablou(int *dest, int *src, int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

int main() {
    // Dimensiunile pentru test
    int dimensiuni[] = {100, 1000, 10000, 100000};
    int numar_teste = 4;

    FILE *fisier = fopen("analiza_empirica.txt", "w");
    if (fisier == NULL) {
        printf("Eroare la deschiderea fisierului!\n");
        return 1;
    }

    printf("\n");
    printf("========================================\n");
    printf("     ANALIZA EMPIRICA - SARCINA 1.2\n");
    printf("========================================\n");
    printf("Se ruleaza testele...\n\n");

    // Scriem antetul tabelului in fisier
    fprintf(fisier, "========================================\n");
    fprintf(fisier, "     ANALIZA EMPIRICA - SARCINA 1.2\n");
    fprintf(fisier, "========================================\n");
    fprintf(fisier, "Data: %s\n", __DATE__);
    fprintf(fisier, "========================================\n\n");

    fprintf(fisier, "+---------------------+------------+------------+------------+------------+\n");
    fprintf(fisier, "| %-19s | %-10s | %-10s | %-10s | %-10s |\n",
            "N", "100", "1000", "10000", "100000");
    fprintf(fisier, "+---------------------+------------+------------+------------+------------+\n");

    srand(time(NULL));

    // Testam Insertion Sort (metoda simpla)
    printf("Testare Insertion Sort...\n");
    fprintf(fisier, "| %-19s |", "Insertion Sort");

    for (int i = 0; i < numar_teste; i++) {
        int n = dimensiuni[i];
        printf("  N = %d... ", n);
        fflush(stdout);

        // Generam tabloul original
        int *tablou_original = (int*)malloc(n * sizeof(int));
        generare_tablou(tablou_original, n);

        // Copiem pentru sortare
        int *tablou_sortare = (int*)malloc(n * sizeof(int));
        copiere_tablou(tablou_sortare, tablou_original, n);

        // Masuram timpul
        double timp;
        insertion_sort(tablou_sortare, n, &timp);

        printf("timp = %.6f sec\n", timp);
        fprintf(fisier, " %-10.6f |", timp);

        free(tablou_original);
        free(tablou_sortare);
    }
    fprintf(fisier, "\n");

    // Testam Quick Sort (metoda avansata)
    printf("\nTestare Quick Sort...\n");
    fprintf(fisier, "| %-19s |", "Quick Sort");

    for (int i = 0; i < numar_teste; i++) {
        int n = dimensiuni[i];
        printf("  N = %d... ", n);
        fflush(stdout);

        // Generam tabloul original
        int *tablou_original = (int*)malloc(n * sizeof(int));
        generare_tablou(tablou_original, n);

        // Copiem pentru sortare
        int *tablou_sortare = (int*)malloc(n * sizeof(int));
        copiere_tablou(tablou_sortare, tablou_original, n);

        // Masuram timpul
        double timp;
        quick_sort(tablou_sortare, n, &timp);

        printf("timp = %.6f sec\n", timp);
        fprintf(fisier, " %-10.6f |", timp);

        free(tablou_original);
        free(tablou_sortare);
    }
    fprintf(fisier, "\n");

    fprintf(fisier, "+---------------------+------------+------------+------------+------------+\n");
    fprintf(fisier, "\n");
    fprintf(fisier, "========================================\n");
    fprintf(fisier, "Nota: Toate timpurile sunt in secunde\n");
    fprintf(fisier, "Tablourile sunt generate aleator cu valori intre 0 si 9999\n");
    fprintf(fisier, "========================================\n");

    fclose(fisier);

    printf("\n========================================\n");
    printf("     ANALIZA COMPLETATA!\n");
    printf("========================================\n");
    printf("Rezultatele au fost salvate in fisierul:\n");
    printf("analiza_empirica.txt\n");
    printf("========================================\n");

    return 0;
}
