#include "cautare.h"

void init_fisier(Tablou *t) {
    t->fisier_log = fopen("rezultate_sarcina2.txt", "w");
    if (t->fisier_log == NULL) {
        printf("Eroare la deschiderea fisierului!\n");
    } else {
        fprintf(t->fisier_log, "=== RAPORT SARCINA 2.1 ===\n");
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

void scrie_timp(Tablou *t, const char *metoda, double timp, int pozitie) {
    if (t->fisier_log) {
        if (pozitie != -1) {
            fprintf(t->fisier_log, "%s: %.6f secunde (gasit la pozitia %d)\n", metoda, timp, pozitie);
        } else {
            fprintf(t->fisier_log, "%s: %.6f secunde (numar negasit)\n", metoda, timp);
        }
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

// Quick Sort pentru sortarea tabloului (necesar pentru binary search)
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

void cautare_linear(Tablou *t) {
    if (t->tablou == NULL) {
        printf("Tabloul nu a fost initializat! Selectati optiunea 1 mai intai.\n");
        return;
    }

    int numar;
    printf("\n=== CAUTARE LINEAR SEARCH ===\n");
    printf("Introduceti numarul cautat: ");
    scanf("%d", &numar);

    double timp;
    int pozitie = linear_search(t->tablou, t->dimensiune, numar, &timp);

    if (pozitie != -1) {
        printf("\nNumarul %d a fost gasit la pozitia %d\n", numar, pozitie);
        printf("Timp cautare: %.6f secunde\n", timp);
    } else {
        printf("\nNumarul %d nu a fost gasit in tablou\n", numar);
        printf("Timp cautare: %.6f secunde\n", timp);
    }

    char buffer[256];
    sprintf(buffer, "\n=== Cautare Linear Search ===\nNumar cautat: %d\n", numar);
    scrie_in_fisier(t, buffer);
    scrie_timp(t, "Linear Search", timp, pozitie);
    scrie_in_fisier(t, "\n");
}

void cautare_binary(Tablou *t) {
    if (t->tablou == NULL) {
        printf("Tabloul nu a fost initializat! Selectati optiunea 1 mai intai.\n");
        return;
    }

    int numar;
    printf("\n=== CAUTARE BINARY SEARCH ===\n");
    printf("ATENTIE! Binary search necesita tablou sortat!\n");
    printf("Tabloul va fi sortat automat inainte de cautare.\n");
    printf("Introduceti numarul cautat: ");
    scanf("%d", &numar);

    // Facem o copie a tabloului pentru a nu modifica originalul
    int *copie = (int*)malloc(t->dimensiune * sizeof(int));
    memcpy(copie, t->tablou, t->dimensiune * sizeof(int));

    // Sortam copia
    printf("Se sorteaza tabloul...\n");
    quick_sort(copie, t->dimensiune);
    printf("Sortare completa.\n");

    double timp;
    int pozitie = binary_search(copie, t->dimensiune, numar, &timp);

    if (pozitie != -1) {
        printf("\nNumarul %d a fost gasit la pozitia %d (dupa sortare)\n", numar, pozitie);
        printf("Timp cautare: %.6f secunde\n", timp);
    } else {
        printf("\nNumarul %d nu a fost gasit in tablou\n", numar);
        printf("Timp cautare: %.6f secunde\n", timp);
    }

    char buffer[256];
    sprintf(buffer, "\n=== Cautare Binary Search ===\nNumar cautat: %d\n", numar);
    scrie_in_fisier(t, buffer);
    scrie_timp(t, "Binary Search", timp, pozitie);
    scrie_in_fisier(t, "\n");

    free(copie);
}
