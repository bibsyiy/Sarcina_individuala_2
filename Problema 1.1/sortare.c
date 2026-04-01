#include "sortare.h"

void init_fisier(Tablou *t) {
    t->fisier_log = fopen("rezultate_sarcina1.txt", "w");
    if (t->fisier_log == NULL) {
        printf("Eroare la deschiderea fisierului!\n");
    } else {
        fprintf(t->fisier_log, "=== RAPORT SARCINA 1.1 ===\n");
        fprintf(t->fisier_log, "Data: %s\n", __DATE__);
        fprintf(t->fisier_log, "==========================\n\n");
        fflush(t->fisier_log);
    }
}

void close_fisier(Tablou *t) {
    if (t->fisier_log) {
        fprintf(t->fisier_log, "\n=== SFARSIT RAPORT ===\n");
        fclose(t->fisier_log);
    }
}

void scrie_in_fisier(Tablou *t, const char *text) {
    if (t->fisier_log) {
        fprintf(t->fisier_log, "%s", text);
        fflush(t->fisier_log);
    }
}

void scrie_timp(Tablou *t, const char *metoda, double timp) {
    if (t->fisier_log) {
        fprintf(t->fisier_log, "Timp executie %s: %.6f secunde\n", metoda, timp);
        fflush(t->fisier_log);
    }
}

void init_random(Tablou *t) {
    printf("Introduceti dimensiunea tabloului: ");
    scanf("%d", &t->dimensiune);

    if (t->dimensiune <= 0) {
        printf("Dimensiune invalida!\n");
        return;
    }

    if (t->tablou != NULL) {
        free(t->tablou);
    }

    t->tablou = (int*)malloc(t->dimensiune * sizeof(int));
    if (t->tablou == NULL) {
        printf("Eroare la alocarea memoriei!\n");
        return;
    }

    srand(time(NULL));
    for (int i = 0; i < t->dimensiune; i++) {
        t->tablou[i] = rand() % 10000;
    }

    printf("Tabloul a fost initializat cu %d numere aleatoare.\n", t->dimensiune);

    char buffer[256];
    sprintf(buffer, "\n=== Initializare tablou ===\nDimensiune: %d\n\n", t->dimensiune);
    scrie_in_fisier(t, buffer);
}

void afisare(Tablou *t) {
    if (t->tablou == NULL) {
        printf("Tabloul nu a fost initializat! Selectati optiunea 1 mai intai.\n");
        return;
    }

    printf("\n=== TABLOU ===\nDimensiune: %d\n", t->dimensiune);
    int limita = (t->dimensiune < 50) ? t->dimensiune : 50;
    for (int i = 0; i < limita; i++) {
        printf("%6d ", t->tablou[i]);
        if ((i + 1) % 10 == 0) printf("\n");
    }
    printf("\n");
    if (t->dimensiune > 50) printf("(Afisate primele 50 elemente)\n\n");

    char buffer[512];
    sprintf(buffer, "=== Afisare tablou ===\nDimensiune: %d\nPrimele 20 elemente: ", t->dimensiune);
    scrie_in_fisier(t, buffer);
    for (int i = 0; i < (t->dimensiune < 20 ? t->dimensiune : 20); i++) {
        sprintf(buffer, "%d ", t->tablou[i]);
        scrie_in_fisier(t, buffer);
    }
    scrie_in_fisier(t, "\n\n");
}

void eliberare_memorie(Tablou *t) {
    if (t->tablou != NULL) {
        free(t->tablou);
        t->tablou = NULL;
        t->dimensiune = 0;
        printf("Memoria a fost eliberata.\n");
        scrie_in_fisier(t, "Memorie eliberata\n\n");
    } else {
        printf("Tabloul nu este alocat.\n");
    }
}

void bubble_sort(int *arr, int n, double *timp) {
    clock_t start = clock();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    clock_t end = clock();
    *timp = (double)(end - start) / CLOCKS_PER_SEC;
}

void selection_sort(int *arr, int n, double *timp) {
    clock_t start = clock();
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) min_idx = j;
        }
        if (min_idx != i) {
            int temp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = temp;
        }
    }
    clock_t end = clock();
    *timp = (double)(end - start) / CLOCKS_PER_SEC;
}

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

void merge(int *arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
}

void merge_sort_rec(int *arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort_rec(arr, left, mid);
        merge_sort_rec(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

void merge_sort(int *arr, int n, double *timp) {
    clock_t start = clock();
    merge_sort_rec(arr, 0, n - 1);
    clock_t end = clock();
    *timp = (double)(end - start) / CLOCKS_PER_SEC;
}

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

void heapify(int *arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest]) largest = left;
    if (right < n && arr[right] > arr[largest]) largest = right;

    if (largest != i) {
        int temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;
        heapify(arr, n, largest);
    }
}

void heap_sort(int *arr, int n, double *timp) {
    clock_t start = clock();
    for (int i = n / 2 - 1; i >= 0; i--) heapify(arr, n, i);
    for (int i = n - 1; i > 0; i--) {
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;
        heapify(arr, i, 0);
    }
    clock_t end = clock();
    *timp = (double)(end - start) / CLOCKS_PER_SEC;
}

void sortare_simple(Tablou *t) {
    if (t->tablou == NULL) {
        printf("Tabloul nu a fost initializat! Selectati optiunea 1 mai intai.\n");
        return;
    }

    int optiune;
    printf("\n=== SORTARE SIMPLA ===\n");
    printf("Alegeti metoda de sortare:\n");
    printf("1. Bubble Sort\n");
    printf("2. Selection Sort\n");
    printf("3. Insertion Sort\n");
    printf("Optiune: ");
    scanf("%d", &optiune);

    int *copie = (int*)malloc(t->dimensiune * sizeof(int));
    memcpy(copie, t->tablou, t->dimensiune * sizeof(int));

    double timp;
    char metoda[20];

    switch (optiune) {
        case 1:
            bubble_sort(copie, t->dimensiune, &timp);
            strcpy(metoda, "Bubble Sort");
            break;
        case 2:
            selection_sort(copie, t->dimensiune, &timp);
            strcpy(metoda, "Selection Sort");
            break;
        case 3:
            insertion_sort(copie, t->dimensiune, &timp);
            strcpy(metoda, "Insertion Sort");
            break;
        default:
            printf("Optiune invalida!\n");
            free(copie);
            return;
    }

    printf("\n%s finalizat in %.6f secunde\n", metoda, timp);

    memcpy(t->tablou, copie, t->dimensiune * sizeof(int));
    free(copie);

    char buffer[256];
    sprintf(buffer, "\n=== Sortare simpla ===\nMetoda aleasa: %s\n", metoda);
    scrie_in_fisier(t, buffer);
    scrie_timp(t, metoda, timp);
    scrie_in_fisier(t, "\n");
}

void sortare_avansata(Tablou *t) {
    if (t->tablou == NULL) {
        printf("Tabloul nu a fost initializat! Selectati optiunea 1 mai intai.\n");
        return;
    }

    int optiune;
    printf("\n=== SORTARE AVANSATA ===\n");
    printf("Alegeti metoda de sortare:\n");
    printf("1. Merge Sort\n");
    printf("2. Quick Sort\n");
    printf("3. Heap Sort\n");
    printf("Optiune: ");
    scanf("%d", &optiune);

    int *copie = (int*)malloc(t->dimensiune * sizeof(int));
    memcpy(copie, t->tablou, t->dimensiune * sizeof(int));

    double timp;
    char metoda[20];

    switch (optiune) {
        case 1:
            merge_sort(copie, t->dimensiune, &timp);
            strcpy(metoda, "Merge Sort");
            break;
        case 2:
            quick_sort(copie, t->dimensiune, &timp);
            strcpy(metoda, "Quick Sort");
            break;
        case 3:
            heap_sort(copie, t->dimensiune, &timp);
            strcpy(metoda, "Heap Sort");
            break;
        default:
            printf("Optiune invalida!\n");
            free(copie);
            return;
    }

    printf("\n%s finalizat in %.6f secunde\n", metoda, timp);

    memcpy(t->tablou, copie, t->dimensiune * sizeof(int));
    free(copie);

    char buffer[256];
    sprintf(buffer, "\n=== Sortare avansata ===\nMetoda aleasa: %s\n", metoda);
    scrie_in_fisier(t, buffer);
    scrie_timp(t, metoda, timp);
    scrie_in_fisier(t, "\n");
}
