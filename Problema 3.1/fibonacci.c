#include "fibonacci.h"

// Creeaza un numar mare cu o capacitate data
BigNumber* create_bignumber(int capacity) {
    BigNumber *num = (BigNumber*)malloc(sizeof(BigNumber));
    num->digits = (char*)calloc(capacity + 1, sizeof(char));
    num->length = 1;
    return num;
}

// Elibereaza memoria pentru un numar mare
void free_bignumber(BigNumber *num) {
    if (num) {
        if (num->digits) free(num->digits);
        free(num);
    }
}

// Aduna doua numere mari: result = a + b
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

// Copiaza un numar mare in altul
void bignumber_copy(BigNumber *dest, BigNumber *src) {
    dest->length = src->length;
    for (int i = 0; i < src->length; i++) {
        dest->digits[i] = src->digits[i];
    }
    dest->digits[src->length] = '\0';
}

// Converteste un numar mare in string
char* bignumber_to_string(BigNumber *num) {
    char *str = (char*)malloc((num->length + 1) * sizeof(char));
    for (int i = 0; i < num->length; i++) {
        str[i] = num->digits[num->length - 1 - i];
    }
    str[num->length] = '\0';
    return str;
}

// Calculeaza Fibonacci folosind metoda iterativa cu numere mari
BigNumber* fibonacci(int n, double *timp) {
    clock_t start = clock();

    if (n < 0) {
        BigNumber *result = create_bignumber(1);
        result->digits[0] = '0';
        result->length = 1;
        clock_t end = clock();
        *timp = (double)(end - start) / CLOCKS_PER_SEC;
        return result;
    }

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

    // Alocam memorie pentru numere
    // Numarul de cifre pentru fib(n) este aproximativ n * log10(phi) ≈ n * 0.208987...
    int capacity = n * 0.21 + 10;
    BigNumber *a = create_bignumber(capacity);
    BigNumber *b = create_bignumber(capacity);
    BigNumber *temp = create_bignumber(capacity);

    // Initializare: fib(0) = 0, fib(1) = 1
    a->digits[0] = '0';
    a->length = 1;
    b->digits[0] = '1';
    b->length = 1;

    // Calcul iterativ
    for (int i = 2; i <= n; i++) {
        bignumber_add(temp, a, b);
        bignumber_copy(a, b);
        bignumber_copy(b, temp);
    }

    // Rezultatul este in b
    BigNumber *result = create_bignumber(b->length);
    bignumber_copy(result, b);

    free_bignumber(a);
    free_bignumber(b);
    free_bignumber(temp);

    clock_t end = clock();
    *timp = (double)(end - start) / CLOCKS_PER_SEC;

    return result;
}

// Salveaza rezultatul in fisier
void save_to_file(int n, char *result, double timp) {
    FILE *fisier = fopen("rezultate_fibonacci.txt", "a");
    if (fisier == NULL) {
        printf("Eroare la deschiderea fisierului!\n");
        return;
    }

    fprintf(fisier, "========================================\n");
    fprintf(fisier, "Fibonacci(%d)\n", n);
    fprintf(fisier, "========================================\n");
    fprintf(fisier, "Rezultat: %s\n", result);
    fprintf(fisier, "Numar cifre: %d\n", (int)strlen(result));
    fprintf(fisier, "Timp calcul: %.6f secunde\n", timp);
    fprintf(fisier, "========================================\n\n");

    fclose(fisier);
}
