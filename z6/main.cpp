#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Artikl* PozArtikl;
typedef struct Racun* PozRacun;

typedef struct Artikl {
    char naziv[50];
    int kolicina;
    float cijena;
    PozArtikl next;
} Artikl;

typedef struct Racun {
    char datum[11];
    PozArtikl artikli;
    PozRacun next;
} Racun;

void umetniArtikl(PozArtikl head, PozArtikl novi) {
    PozArtikl curr = head;

    while (curr->next != NULL &&
        strcmp(curr->next->naziv, novi->naziv) <= 0) {
        curr = curr->next;
    }

    novi->next = curr->next;
    curr->next = novi;
}

void umetniRacun(PozRacun head, PozRacun novi) {
    PozRacun curr = head;

    while (curr->next != NULL &&
        strcmp(curr->next->datum, novi->datum) <= 0) {
        curr = curr->next;
    }

    novi->next = curr->next;
    curr->next = novi;
}

int ucitajRacun(PozRacun head, char* imeDatoteke) {
    FILE* fp = fopen(imeDatoteke, "r");
    PozRacun novi = (PozRacun)malloc(sizeof(Racun));
    PozArtikl noviArtikl;
    char naziv[50];
    int kolicina;
    float cijena;

    if (fp == NULL || novi == NULL) {
        if (fp != NULL)
            fclose(fp);
        free(novi);
        return 0;
    }

    fscanf(fp, "%10s", novi->datum);

    novi->artikli = (PozArtikl)malloc(sizeof(Artikl));

    if (novi->artikli == NULL) {
        free(novi);
        fclose(fp);
        return 0;
    }

    novi->artikli->next = NULL;
    novi->next = NULL;

    while (fscanf(fp, " %49[^\n]", naziv) == 1) {
        fscanf(fp, "%d", &kolicina);
        fscanf(fp, "%f", &cijena);

        noviArtikl = (PozArtikl)malloc(sizeof(Artikl));

        if (noviArtikl == NULL) {
            fclose(fp);
            return 0;
        }

        strcpy(noviArtikl->naziv, naziv);
        noviArtikl->kolicina = kolicina;
        noviArtikl->cijena = cijena;
        noviArtikl->next = NULL;

        umetniArtikl(novi->artikli, noviArtikl);
    }

    fclose(fp);

    umetniRacun(head, novi);

    return 1;
}

void ucitajSve(PozRacun head) {
    FILE* fp = fopen("racuni.txt", "r");
    char imeDatoteke[200];

    if (fp == NULL) {
        printf("Greska pri otvaranju racuni.txt!\n");
        return;
    }

    while (fscanf(fp, "%s", imeDatoteke) == 1) ucitajRacun(head, imeDatoteke);

    fclose(fp);
}

void ispis(PozRacun head) {
    PozRacun curr = head->next;
    PozArtikl temp;

    while (curr != NULL) {
        printf("\nDatum: %s\n", curr->datum);

        temp = curr->artikli->next;

        while (temp != NULL) {
            printf("%s, %d, %f\n",
                temp->naziv,
                temp->kolicina,
                temp->cijena);

            temp = temp->next;
        }

        curr = curr->next;
    }
}

void upit(PozRacun head) {
    char naziv[50];
    char datumOd[11];
    char datumDo[11];

    PozRacun curr;
    PozArtikl temp;

    int ukupnaKolicina = 0;
    float ukupnaCijena = 0;

    printf("\nUnesite naziv artikla: ");
    scanf(" %49[^\n]", naziv);

    printf("Unesite pocetni datum (YYYY-MM-DD): ");
    scanf("%10s", datumOd);

    printf("Unesite zavrsni datum (YYYY-MM-DD): ");
    scanf("%10s", datumDo);

    if (strcmp(datumOd, datumDo) > 0) {
        printf("Neispravan vremenski raspon!\n");
        return;
    }

    curr = head->next;

    while (curr != NULL) {
        if (strcmp(curr->datum, datumOd) >= 0 &&
            strcmp(curr->datum, datumDo) <= 0) {

            temp = curr->artikli->next;

            while (temp != NULL) {
                if (strcmp(temp->naziv, naziv) == 0) {
                    ukupnaKolicina += temp->kolicina;
                    ukupnaCijena += temp->kolicina * temp->cijena;
                }

                temp = temp->next;
            }
        }

        curr = curr->next;
    }

    printf("\nRezultati upita:\n");
    printf("Artikl: %s\n", naziv);
    printf("Ukupna kolicina: %d\n", ukupnaKolicina);
    printf("Ukupno potroseno: %f EUR\n", ukupnaCijena);
}

void oslobodiArtikle(PozArtikl head) {
    PozArtikl temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

void oslobodiSve(PozRacun head) {
    PozRacun curr = head->next;
    PozRacun temp;

    while (curr != NULL) {
        temp = curr;
        curr = curr->next;

        oslobodiArtikle(temp->artikli);
        free(temp);
    }

    head->next = NULL;
}

int main() {
    Racun head;
    int izbor;

    head.next = NULL;

    ucitajSve(&head);

    printf("Ucitani racuni:\n");
    ispis(&head);

    do {
        printf("\n1 - Upit za artikl");
        printf("\n0 - Izlaz");
        printf("\nOdabir: ");

        scanf("%d", &izbor);
        getchar();

        switch (izbor) {
        case 1:
            upit(&head);
            break;

        case 0:
            printf("Kraj programa.\n");
            break;

        default:
            printf("Neispravan odabir!\n");
        }

    } while (izbor != 0);

    oslobodiSve(&head);

    return 0;
}