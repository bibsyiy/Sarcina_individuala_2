#include "fibonacci.h"

int main() {
    int optiune;
    int n;
    double timp;
    BigNumber *rezultat;
    char *rezultat_str;

    printf("\n");
    printf("========================================\n");
    printf("     PROGRAM FIBONACCI - SARCINA 3.1\n");
    printf("========================================\n");
    printf("Domeniu valid pentru N: [50, 1000000]\n");
    printf("Algoritmul poate calcula fib(50) ... fib(1000000)\n");
    printf("========================================\n\n");

    do {
        printf("\n");
        printf("========================================\n");
        printf("     MENIU PRINCIPAL - SARCINA 3.1\n");
        printf("========================================\n");
        printf("1. Calculeaza Fibonacci pentru un N specific\n");
        printf("2. Ruleaza testele pentru N = 50, 100, 1000, 10000, 100000, 1000000\n");
        printf("0. Iesire\n");
        printf("========================================\n");
        printf("Optiune: ");
        scanf("%d", &optiune);

        switch (optiune) {
            case 1:
                printf("\nIntroduceti pozitia N (intre 50 si 1000000): ");
                scanf("%d", &n);

                if (n < 50 || n > 1000000) {
                    printf("Eroare: N trebuie sa fie intre 50 si 1.000.000!\n");
                    break;
                }

                printf("\nSe calculeaza Fibonacci(%d)...\n", n);
                rezultat = fibonacci(n, &timp);
                rezultat_str = bignumber_to_string(rezultat);

                printf("\n========================================\n");
                printf("REZULTAT:\n");
                printf("Fibonacci(%d) = %s\n", n, rezultat_str);
                printf("Numar cifre: %d\n", (int)strlen(rezultat_str));
                printf("Timp calcul: %.6f secunde\n", timp);
                printf("========================================\n");

                // Salvam in fisier
                save_to_file(n, rezultat_str, timp);

                free(rezultat_str);
                free_bignumber(rezultat);
                break;

            case 2:
                printf("\n=== Rulare teste automate ===\n");
                printf("Domeniu: N = 50, 100, 1000, 10000, 100000, 1000000\n\n");

                // Testele cerute in intervalul [50, 1000000]
                int test_values[] = {50, 100, 1000, 10000, 100000, 1000000};
                int num_tests = 6;

                for (int i = 0; i < num_tests; i++) {
                    n = test_values[i];
                    printf("Calcul Fibonacci(%d)... ", n);
                    fflush(stdout);

                    rezultat = fibonacci(n, &timp);
                    rezultat_str = bignumber_to_string(rezultat);

                    printf("gata! (numar cifre: %d, timp: %.6f sec)\n",
                           (int)strlen(rezultat_str), timp);

                    // Salvam in fisier
                    save_to_file(n, rezultat_str, timp);

                    free(rezultat_str);
                    free_bignumber(rezultat);
                }

                printf("\n=== Teste finalizate! ===\n");
                printf("Rezultatele au fost salvate in fisierul: rezultate_fibonacci.txt\n");
                break;

            case 0:
                printf("Iesire program...\n");
                break;

            default:
                printf("Optiune invalida! Incercati din nou.\n");
        }
    } while (optiune != 0);

    return 0;
}
