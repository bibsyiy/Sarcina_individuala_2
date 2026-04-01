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
BigNumber* create_bignumber(int capacity) {
    BigNumber *num = (BigNumber*)malloc(sizeof(BigNumber));
    num->digits = (char*)calloc(capacity + 1, sizeof(char));
    num->length = 1;
    return num;
}

void free_bignumber(BigNumber *num) {
    if (num) {
        if (num->digits) free(num->digits);
        free(num);
    }
}

void bignumber_add(BigNumber *result, BigNumber *a, BigNumber *b) {
    int max_len = (a->length > b->length) ? a->length : b->length;
    int carry = 0;
    int i;

    for (i = 0; i < max_len; i++) {
        int digit_a = (i < a->length) ? (a->digits[i] - '0') : 0;
        int digit_b = (i < b->length) ? (b->digits[i] - '0') : 0;
        int sum = digit_a + digit_b + carry;

        result->digits[i] = (sum % 10) + '0';
        carry = sum / 10;
    }

    if (carry) {
        result->digits[i] = carry + '0';
        result->length = max_len + 1;
    } else {
        result->length = max_len;
    }
    result->digits[result->length] = '\0';
}

void bignumber_copy(BigNumber *dest, BigNumber *src) {
    dest->length = src->length;
    for (int i = 0; i < src->length; i++) {
        dest->digits[i] = src->digits[i];
    }
    dest->digits[src->length] = '\0';
}

char* bignumber_to_string(BigNumber *num) {
    char *str = (char*)malloc((num->length + 1) * sizeof(char));
    for (int i = 0; i < num->length; i++) {
        str[i] = num->digits[num->length - 1 - i];
    }
    str[num->length] = '\0';
    return str;
}

// Calculeaza Fibonacci si masoara timpul
BigNumber* fibonacci(int n, double *timp) {
    clock_t start = clock();

    if (n == 0) {
        BigNumber *result = create_bignumber(1);
        result->digits[0] = '0';
        result->length = 1;
        clock_t end = clock();
        *timp = (double)(end - start) / CLOCKS_PER_SEC;
        return result;
    }

    if (n == 1) {
        BigNumber *result = create_bignumber(1);
        result->digits[0] = '1';
        result->length = 1;
        clock_t end = clock();
        *timp = (double)(end - start) / CLOCKS_PER_SEC;
        return result;
    }

    // Estimare capacitate: fib(n) are aproximativ n * log10(phi) cifre
    int capacity = n * 0.21 + 10;
    BigNumber *a = create_bignumber(capacity);
    BigNumber *b = create_bignumber(capacity);
    BigNumber *temp = create_bignumber(capacity);

    a->digits[0] = '0';
    a->length = 1;
    b->digits[0] = '1';
    b->length = 1;

    for (int i = 2; i <= n; i++) {
        bignumber_add(temp, a, b);
        bignumber_copy(a, b);
        bignumber_copy(b, temp);
    }

    BigNumber *result = create_bignumber(b->length);
    bignumber_copy(result, b);

    free_bignumber(a);
    free_bignumber(b);
    free_bignumber(temp);

    clock_t end = clock();
    *timp = (double)(end - start) / CLOCKS_PER_SEC;

    return result;
}

int main() {
    // Valorile N conform cerintei
    int valori_N[] = {50, 100, 1000, 10000, 100000, 1000000};
    int numar_valori = 6;

    FILE *fisier = fopen("analiza_fibonacci.txt", "w");
    if (fisier == NULL) {
        printf("Eroare la deschiderea fisierului!\n");
        return 1;
    }

    printf("\n");
    printf("============================================================\n");
    printf("     ANALIZA EMPIRICA - SARCINA 3.2\n");
    printf("     Calculul numerelor Fibonacci\n");
    printf("============================================================\n\n");

    // Scriem antetul tabelului in fisier
    fprintf(fisier, "============================================================\n");
    fprintf(fisier, "     ANALIZA EMPIRICA - SARCINA 3.2\n");
    fprintf(fisier, "     Calculul numerelor Fibonacci\n");
    fprintf(fisier, "============================================================\n");
    fprintf(fisier, "Data: %s\n", __DATE__);
    fprintf(fisier, "============================================================\n\n");

    // Tabelul principal
    fprintf(fisier, "+------------+------------+------------+------------+------------+------------+------------+\n");
    fprintf(fisier, "| %-10s | %-10s | %-10s | %-10s | %-10s | %-10s | %-10s |\n",
            "N", "50", "100", "1000", "10000", "100000", "1000000");
    fprintf(fisier, "+------------+------------+------------+------------+------------+------------+------------+\n");

    // Calculam Fibonacci pentru fiecare N
    printf("Se calculeaza numerele Fibonacci...\n\n");
    fprintf(fisier, "| %-10s |", "Fibonacci");

    for (int i = 0; i < numar_valori; i++) {
        int n = valori_N[i];
        double timp;

        printf("Calcul Fibonacci(%d)... ", n);
        fflush(stdout);

        BigNumber *rezultat = fibonacci(n, &timp);
        char *rezultat_str = bignumber_to_string(rezultat);

        printf("gata! (numar cifre: %d, timp: %.6f sec)\n",
               (int)strlen(rezultat_str), timp);

        // Scriem timpul in tabel
        fprintf(fisier, " %-10.6f |", timp);

        // Salvam si rezultatele complete in fisier
        fprintf(fisier, "\n");
        fprintf(fisier, "// Rezultatul pentru N=%d:\n", n);
        fprintf(fisier, "// Fibonacci(%d) = %s\n", n, rezultat_str);
        fprintf(fisier, "// Numar cifre: %d\n", (int)strlen(rezultat_str));
        fprintf(fisier, "// Timp calcul: %.6f secunde\n", timp);
        fprintf(fisier, "\n");

        free(rezultat_str);
        free_bignumber(rezultat);
    }

    fprintf(fisier, "+------------+------------+------------+------------+------------+------------+------------+\n");
    fprintf(fisier, "\n");

    // Adaugam si un tabel cu numarul de cifre
    fprintf(fisier, "============================================================\n");
    fprintf(fisier, "     NUMARUL DE CIFRE PENTRU FIECARE N\n");
    fprintf(fisier, "============================================================\n\n");

    fprintf(fisier, "+------------+------------+------------+------------+------------+------------+------------+\n");
    fprintf(fisier, "| %-10s | %-10s | %-10s | %-10s | %-10s | %-10s | %-10s |\n",
            "N", "50", "100", "1000", "10000", "100000", "1000000");
    fprintf(fisier, "+------------+------------+------------+------------+------------+------------+------------+\n");
    fprintf(fisier, "| %-10s |", "Cifre");

    // Recalculam pentru a afisa numarul de cifre
    for (int i = 0; i < numar_valori; i++) {
        int n = valori_N[i];
        double timp;

        BigNumber *rezultat = fibonacci(n, &timp);
        char *rezultat_str = bignumber_to_string(rezultat);
        int numar_cifre = strlen(rezultat_str);

        fprintf(fisier, " %-10d |", numar_cifre);

        free(rezultat_str);
        free_bignumber(rezultat);
    }
    fprintf(fisier, "\n");
    fprintf(fisier, "+------------+------------+------------+------------+------------+------------+------------+\n");

    // Adaugam note explicative
    fprintf(fisier, "\n");
    fprintf(fisier, "============================================================\n");
    fprintf(fisier, "NOTE:\n");
    fprintf(fisier, "- Timpurile sunt masurate in secunde\n");
    fprintf(fisier, "- Algoritmul foloseste numere mari (BigNumber)\n");
    fprintf(fisier, "- Complexitatea algoritmului este O(n)\n");
    fprintf(fisier, "- Pentru N=1000000, numarul are aproximativ 208.988 de cifre\n");
    fprintf(fisier, "============================================================\n");

    fclose(fisier);

    printf("\n============================================================\n");
    printf("     ANALIZA COMPLETATA!\n");
    printf("============================================================\n");
    printf("Rezultatele au fost salvate in fisierul:\n");
    printf("analiza_fibonacci.txt\n");
    printf("============================================================\n");

    return 0;
}
