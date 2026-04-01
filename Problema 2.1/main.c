#include "cautare.h"

int main() {
    Tablou t;
    t.tablou = NULL;
    t.dimensiune = 0;

    init_fisier(&t);

    int optiune;

    do {
        printf("\n");
        printf("========================================\n");
        printf("     MENIU PRINCIPAL - SARCINA 2.1\n");
        printf("========================================\n");
        printf("1. Initializarea tabloului cu numere aleatorii\n");
        printf("2. Afisarea tabloului\n");
        printf("3. Eliberarea memoriei tabloului\n");
        printf("4. Cautare Linear Search + timp\n");
        printf("5. Cautare Binary Search + timp\n");
        printf("0. Iesire\n");
        printf("========================================\n");
        printf("Optiune: ");
        scanf("%d", &optiune);

        switch (optiune) {
            case 1:
                init_random(&t);
                break;
            case 2:
                afisare(&t);
                break;
            case 3:
                eliberare_memorie(&t);
                break;
            case 4:
                cautare_linear(&t);
                break;
            case 5:
                cautare_binary(&t);
                break;
            case 0:
                printf("Iesire program...\n");
                break;
            default:
                printf("Optiune invalida! Incercati din nou.\n");
        }
    } while (optiune != 0);

    if (t.tablou != NULL) {
        free(t.tablou);
    }
    close_fisier(&t);

    printf("\nProgram terminat. Verificati fisierul rezultate_sarcina2.txt\n");

    return 0;
}
