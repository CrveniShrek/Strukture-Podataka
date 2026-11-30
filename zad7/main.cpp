#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Direktorij* poz;
typedef struct Direktorij {
    char ime[30];
    poz roditelj;
    poz dijete;
    poz brat;
} Direktorij;

poz stvori(char* ime, poz roditelj) {
    poz novi = (poz)malloc(sizeof(Direktorij));

    if (novi == NULL)
        return NULL;

    strcpy(novi->ime, ime);
    novi->roditelj = roditelj;
    novi->dijete = NULL;
    novi->brat = NULL;

    return novi;
}

void md(poz curr) {
    char ime[30];
    poz novi, temp;

    printf("Ime novog direktorija: ");
    scanf("%29s", ime);

    temp = curr->dijete;

    while (temp != NULL) {
        if (strcmp(temp->ime, ime) == 0) {
            printf("Direktorij vec postoji!\n");
            return;
        }
        temp = temp->brat;
    }

    novi = stvori(ime, curr);

    if (novi == NULL) {
        printf("Greska pri alokaciji!\n");
        return;
    }

    if (curr->dijete == NULL)
        curr->dijete = novi;
    else {
        temp = curr->dijete;

        while (temp->brat != NULL)
            temp = temp->brat;

        temp->brat = novi;
    }

    printf("Direktorij uspjesno stvoren!\n");
}

void cd(poz* curr) {
    char ime[30];
    poz temp = (*curr)->dijete;

    printf("Ime direktorija: ");
    scanf("%29s", ime);

    while (temp != NULL && strcmp(temp->ime, ime) != 0)
        temp = temp->brat;

    if (temp == NULL)
        printf("Direktorij ne postoji!\n");
    else {
        *curr = temp;
        printf("Usli ste u direktorij %s\n", (*curr)->ime);
    }
}

void cd_nazad(poz* curr) {
    if ((*curr)->roditelj != NULL) {
        *curr = (*curr)->roditelj;
        printf("Vraceni ste u direktorij %s\n", (*curr)->ime);
    }
    else
        printf("Vec ste u pocetnom direktoriju!\n");
}

void dir(poz curr) {
    poz temp = curr->dijete;

    printf("Sadrzaj direktorija %s:\n", curr->ime);

    if (temp == NULL)
        printf("Direktorij je prazan.\n");

    while (temp != NULL) {
        printf("%s\n", temp->ime);
        temp = temp->brat;
    }
}

void obrisi(poz curr) {
    if (curr == NULL)
        return;

    obrisi(curr->dijete);
    obrisi(curr->brat);
    free(curr);
}

int main() {
    char ime[3] = "C:";
    poz root = stvori(ime, NULL);
    poz curr = root;
    int izbor;

    if (root == NULL)
        return 1;

    do {
        printf("\nTrenutni direktorij: %s\n", curr->ime);
        printf("\n1 - md");
        printf("\n2 - cd dir");
        printf("\n3 - cd..");
        printf("\n4 - dir");
        printf("\n5 - izlaz");
        printf("\nOdabir: ");

        scanf("%d", &izbor);

        switch (izbor) {
        case 1:
            md(curr);
            break;
        case 2:
            cd(&curr);
            break;
        case 3:
            cd_nazad(&curr);
            break;
        case 4:
            dir(curr);
            break;
        case 5:
            printf("Izlaz iz programa.\n");
            break;
        default:
            printf("Neispravan odabir!\n");
        }

    } while (izbor != 5);

    obrisi(root);

    return 0;
}